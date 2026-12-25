/*
 * SPDX-FileCopyrightText: 2025 Bohdan Onofriichuk <bogdan.onofriuchuk@gmail.com>
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "forecastcontrol.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>

#include "weatherdatamonitor_p.h"

#include <Sonic/Logging/Log>

SONIC_LOGGING_COMPONENT("org.sonicde.workspace-addons.weather")

using namespace Qt::StringLiterals;

inline constexpr QLatin1StringView LOGIN1_SERVICE("org.freedesktop.login1");
inline constexpr QLatin1StringView CONSOLEKIT2_SERVICE("org.freedesktop.ConsoleKit");

// Constructor
ForecastControl::ForecastControl(QObject *parent)
    : QObject(parent)
{
    sonicDebug() << "ForecastControl: start initializing";
    m_updateTimer = new QTimer(this);
    m_updateTimer->setSingleShot(false);
    connect(m_updateTimer, &QTimer::timeout, this, [this]() {
        sonicDebug() << "ForecastControl: UpdateTimer: start updating forecast info";
        updateForecastInfo();
    });

    if (QDBusConnection::systemBus().interface()->isServiceRegistered(LOGIN1_SERVICE)) {
        m_login1Interface = std::make_unique<QDBusInterface>(LOGIN1_SERVICE,
                                                             u"/org/freedesktop/login1"_s,
                                                             u"org.freedesktop.login1.Manager"_s,
                                                             QDBusConnection::systemBus(),
                                                             this);
    }

    // if login1 isn't available, try using the same interface with ConsoleKit2
    if (!m_login1Interface && QDBusConnection::systemBus().interface()->isServiceRegistered(CONSOLEKIT2_SERVICE)) {
        m_login1Interface = std::make_unique<QDBusInterface>(CONSOLEKIT2_SERVICE,
                                                             u"/org/freedesktop/ConsoleKit/Manager"_s,
                                                             u"org.freedesktop.ConsoleKit.Manager"_s,
                                                             QDBusConnection::systemBus(),
                                                             this);
    }

    // "resuming" signal. Used to update the forecast if it is outdated when system wakes up from sleep
    if (m_login1Interface) {
        connect(m_login1Interface.get(), SIGNAL(PrepareForSleep(bool)), this, SLOT(onSleepStateChanged(bool)));
    }

    sonicDebug() << "ForecastControl: get instance of WeatherDataMonitor";
    m_weatherDataMonitor = WeatherDataMonitor::instance();
    sonicDebug() << "ForecastControl: successfully initialized";
}

QVariant ForecastControl::getForecast()
{
    if (m_forecastData && m_forecastData->forecast()) {
        return QVariant::fromValue(*m_forecastData->forecast());
    }
    return {};
}

// Destructor
ForecastControl::~ForecastControl()
{
    sonicDebug() << "ForecastControl: destroying";
}

QBindable<ForecastControl::Status> ForecastControl::bindableStatus()
{
    return &m_status;
}

void ForecastControl::onWeatherDataUpdated()
{
    sonicDebug() << "ForecastControl: weatherDataUpdated signal received";
    if (!m_forecastData->forecast() || m_forecastData->forecast()->isError()) {
        sonicDebug() << "ForecastControl: forecast data didn't updated due to error";
        m_status = Timeout;
        Q_EMIT forecastChanged();
    }

    m_status = Normal;

    Q_EMIT forecastChanged();

    sonicDebug() << "ForecastControl: weatherDataUpdated successfully updated";
}

void ForecastControl::onSleepStateChanged(bool active)
{
    sonicDebug() << "ForecastControl: sleepStateChanged signal received";
    if (!active && m_forecastData) {
        sonicDebug() << "ForecastControl: try to update forecast";
        updateForecastInfo();
        m_updateTimer->start();
    }
}

void ForecastControl::setUpdateInterval(int minutes)
{
    // stop forecast update if minutes is zero
    if (minutes == 0) {
        if (m_updateTimer->isActive()) {
            sonicDebug() << "ForecastControl: stop active timer";
            m_updateTimer->stop();
        }
        return;
    }

    sonicDebug() << "ForecastControl: set new update interval";
    m_updateTimer->setInterval(std::chrono::minutes(minutes));
    m_updateTimer->start();
}

bool ForecastControl::setForecastLocation(const QString &provider, const QString &place)
{
    sonicDebug() << "ForecastControl: set new forecast location";
    if (m_forecastData) {
        sonicDebug() << "ForecastControl: remove old forecast location";
        m_forecastData.reset();
    }

    if (provider.isEmpty() || place.isEmpty()) {
        m_status = NeedsConfiguration;
        return false;
    }

    m_forecastData = m_weatherDataMonitor->getForecastData(provider, place);

    if (!m_forecastData) {
        sonicDebug() << "ForecastControl: error when receiving new forecastData from weatherDataMonitor";
        m_status = Timeout;
        return false;
    }

    connect(m_forecastData.get(), &ForecastData::forecastUpdated, this, &ForecastControl::onWeatherDataUpdated);

    updateForecastInfo();

    sonicDebug() << "ForecastControl: forecast data successfully updated";

    return true;
}

void ForecastControl::updateForecastInfo()
{
    sonicDebug() << "ForecastControl: begin update forecast info";

    m_status = Connecting;

    if (!m_forecastData) {
        sonicDebug() << "ForecastControl: error: forecastData is empty";
        m_status = Timeout;
        return;
    }

    // Check is forecast is outdated before request update. It is possible that the forecast
    // was update from another applet instance.
    if (!isDataOutdated()) {
        sonicDebug() << "ForecastControl: forecast is not outdated. Skipping";
        m_status = Normal;
        Q_EMIT forecastChanged();
        return;
    }

    m_weatherDataMonitor->updateForecastData(m_forecastData);

    sonicDebug() << "ForecastControl: successfully updated";

    Q_EMIT forecastChanged();
}

bool ForecastControl::isDataOutdated() const
{
    sonicDebug() << "ForecastControl: check if forecast data is outdated";

    QDateTime lastUpdate = m_forecastData->lastUpdateTime();

    if (!lastUpdate.isValid()) {
        sonicDebug() << "ForecastControl: forecastData contains invalid update time! Updating";
        return true;
    }

    lastUpdate = lastUpdate.addMSecs(m_updateTimer->interval());

    return lastUpdate <= QDateTime::currentDateTime();
}

#include "moc_forecastcontrol.cpp"

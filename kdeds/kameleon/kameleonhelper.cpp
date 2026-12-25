/*
    SPDX-FileCopyrightText: 2024 Natalie Clarius <natalie.clarius@kde.org>
    SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "kameleonhelper.h"

#include <KAuth/HelperSupport>

#include <QFile>
#include <QFileInfo>

#include <Sonic/Logging/Logging>

SONIC_LOGGING_COMPONENT("org.sonicde.workspace-addons.kameleonhelper")

namespace {
// KAUTH_HELPER_MAIN installs KAuth's syslog handler before it constructs QCoreApplication; this runs from
// that constructor, so the explicit install replaces KAuth's handler with Sonic Logging.
void installSonicLogging()
{
    Sonic::Logging::install();
}
}
Q_COREAPP_STARTUP_FUNCTION(installSonicLogging)

KAuth::ActionReply KameleonHelper::writecolor(const QVariantMap &args)
{
    QStringList devices = args.value(QStringLiteral("devices")).toStringList();
    QStringList colors = args.value(QStringLiteral("colors")).toStringList();
    if (devices.length() != colors.length()) {
        sonicWarning() << "lists of devices and colors do not match in length";
        return KAuth::ActionReply::HelperErrorReply();
    }
    for (int i = 0; i < devices.length(); ++i) {
        QString device = devices.at(i);
        if (device.contains(QLatin1String("..")) || device.contains(QLatin1Char('/'))) {
            sonicWarning() << "invalid device name" << device;
            return KAuth::ActionReply::HelperErrorReply();
        }

        QByteArray color = colors.at(i).toUtf8();
        if (!(color.length() >= QByteArray("0 0 0").length() && color.length() <= QByteArray("255 255 255").length())) {
            sonicWarning() << "invalid RGB color" << color << "for device" << device;
            return KAuth::ActionReply::HelperErrorReply();
        }

        QFile file(QStringLiteral(LED_SYSFS_PATH) + device + QStringLiteral(LED_RGB_FILE));
        if (!file.open(QIODevice::WriteOnly | QIODevice::ExistingOnly)) {
            sonicWarning() << "Opening" << file.fileName() << "failed:" << file.error() << file.errorString();
            return KAuth::ActionReply::HelperErrorReply();
        }
        const int bytesWritten = file.write(color);
        if (bytesWritten == -1) {
            sonicWarning() << "writing to" << file.fileName() << "failed:" << file.error() << file.errorString();
            return KAuth::ActionReply::HelperErrorReply();
        }
        sonicDebug() << "wrote" << color << "to" << device;
    }

    return KAuth::ActionReply::SuccessReply();
}

KAUTH_HELPER_MAIN("org.kde.kameleonhelper", KameleonHelper)

#include "moc_kameleonhelper.cpp"

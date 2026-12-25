# SPDX-FileCopyrightText: 2024 Natalie Clarius <natalie.clarius@kde.org>
# SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL

kcoreaddons_add_plugin(kameleon
    SOURCES
        kameleon.cpp
        kameleon.h
        backend.cpp
        sysfs/sysfs.cpp
        qmk/qmk.cpp
    INSTALL_NAMESPACE
        "kf6/kded")

target_link_libraries(kameleon
                      KF6::CoreAddons
                      KF6::I18n
                      KF6::AuthCore
                      KF6::ConfigCore
                      KF6::ConfigGui
                      KF6::DBusAddons
                      KF6::WidgetsAddons
                      Sonic::Logging)

########### kauth helper ################
add_executable(kameleonhelper)
target_sources(kameleonhelper PRIVATE kameleonhelper.cpp kameleonhelper.h)

target_link_libraries(kameleonhelper
    Qt6::Core
    KF6::AuthCore
    KF6::CoreAddons
    Sonic::Logging
)

install(TARGETS kameleonhelper DESTINATION ${KAUTH_HELPER_INSTALL_DIR})

kauth_install_helper_files(kameleonhelper org.kde.kameleonhelper root)
kauth_install_actions(org.kde.kameleonhelper kameleonhelper.actions)

# FreeBSD is missing dependencies to CI.
if(NOT CMAKE_SYSTEM_NAME MATCHES FreeBSD)
    add_subdirectory(qmk/qmk-dbus-helper)
endif()

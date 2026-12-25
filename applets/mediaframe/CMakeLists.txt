plasma_add_applet(org.kde.plasma.mediaframe GENERATE_APPLET_CLASS
    QML_SOURCES
        qml/main.qml
        qml/ConfigBehavior.qml
        qml/ConfigMedia.qml
        qml/config.qml
    CPP_SOURCES
        mediaframe.cpp
    RESOURCES
        main.xml
)

target_link_libraries(org.kde.plasma.mediaframe PRIVATE
    Qt::Core
    Qt::Qml
    Qt::Quick
    KF6::I18n
    KF6::KIOCore
    Sonic::Logging
)

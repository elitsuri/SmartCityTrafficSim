# File: SmartCityTrafficSim.pro
QT += core gui widgets concurrent

CONFIG += c++17

TARGET = SmartCityTrafficSim
TEMPLATE = app

SOURCES += \
    main.cpp \
    GlobalConfig.cpp \
    Logger.cpp \
    Node.cpp \
    RoadSegment.cpp \
    Vehicle.cpp \
    TrafficLight.cpp \
    PublicTransportRoute.cpp \
    PathFindingService.cpp \
    StatisticsService.cpp \
    TrafficEngine.cpp \
    SimulationState.cpp \
    Command.cpp \
    MapFactory.cpp \
    VehicleFactory.cpp \
    MainWindow.cpp \
    MapView.cpp \
    TrafficInspector.cpp \
    ControlPanel.cpp

HEADERS += \
    GlobalConfig.h \
    Logger.h \
    Node.h \
    RoadSegment.h \
    Vehicle.h \
    TrafficLight.h \
    PublicTransportRoute.h \
    PathFindingService.h \
    StatisticsService.h \
    TrafficEngine.h \
    SimulationState.h \
    Command.h \
    MapFactory.h \
    VehicleFactory.h \
    MainWindow.h \
    MapView.h \
    TrafficInspector.h \
    ControlPanel.h

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

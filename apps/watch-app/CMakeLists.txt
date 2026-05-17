cmake_minimum_required(VERSION 3.16)
project(meshwatch_watch_app LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(CheckPIESupported)
check_pie_supported()

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Qml Quick)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Qml Quick)

add_executable(meshwatch-watch-app
    src/app/AppController.cpp
    src/app/AppController.h
    src/app/AppState.cpp
    src/app/AppState.h
    src/app/MessageListModel.cpp
    src/app/MessageListModel.h
    src/app/NodeListModel.cpp
    src/app/NodeListModel.h
    src/domain/models/AppTypes.h
    src/domain/models/CommandResult.h
    src/domain/models/ConnectionUpdate.h
    src/domain/models/DirectPairingRequest.h
    src/domain/models/DirectPairingResult.h
    src/domain/models/MessageSummary.h
    src/domain/models/NodeSummary.h
    src/domain/models/SyncSnapshot.h
    src/domain/models/WatchCommand.h
    src/main.cpp
    src/transport/BridgeSyncClient.h
    src/transport/DirectBleClient.h
    src/transport/MockBridgeSyncClient.cpp
    src/transport/MockBridgeSyncClient.h
    src/transport/MockDirectBleClient.cpp
    src/transport/MockDirectBleClient.h
    qml/qml.qrc
)

target_compile_features(meshwatch-watch-app PRIVATE cxx_std_17)
set_target_properties(meshwatch-watch-app PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

target_link_libraries(meshwatch-watch-app PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Qml
    Qt${QT_VERSION_MAJOR}::Quick
)

target_link_options(meshwatch-watch-app PRIVATE ${CMAKE_CXX_LINK_PIE_FLAGS})

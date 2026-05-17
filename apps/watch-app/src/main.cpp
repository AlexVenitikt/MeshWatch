#include <QGuiApplication>
#include <QMetaType>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "app/AppController.h"
#include "app/AppState.h"
#include "domain/models/CommandResult.h"
#include "domain/models/ConnectionUpdate.h"
#include "domain/models/DirectPairingRequest.h"
#include "domain/models/DirectPairingResult.h"
#include "domain/models/MessageSummary.h"
#include "domain/models/NodeSummary.h"
#include "domain/models/SyncSnapshot.h"
#include "domain/models/WatchCommand.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("MeshWatch"));
    app.setOrganizationName(QStringLiteral("MeshWatch"));

    qRegisterMetaType<NodeSummary>("NodeSummary");
    qRegisterMetaType<MessageSummary>("MessageSummary");
    qRegisterMetaType<ConnectionUpdate>("ConnectionUpdate");
    qRegisterMetaType<SyncSnapshot>("SyncSnapshot");
    qRegisterMetaType<WatchCommand>("WatchCommand");
    qRegisterMetaType<CommandResult>("CommandResult");
    qRegisterMetaType<DirectPairingRequest>("DirectPairingRequest");
    qRegisterMetaType<DirectPairingResult>("DirectPairingResult");

    QQmlApplicationEngine engine;
    AppState appState;
    AppController appController;

    QObject::connect(&appController, &AppController::initialSnapshotReady, &appState, &AppState::applyInitialSnapshot);
    QObject::connect(&appController, &AppController::connectionStateChanged, &appState, &AppState::applyConnectionState);
    QObject::connect(&appController, &AppController::messageReceived, &appState, &AppState::applyIncomingMessage);
    QObject::connect(&appController, &AppController::nodeUpdated, &appState, &AppState::applyNodeUpdate);
    QObject::connect(&appState, &AppState::commandRequested, &appController, &AppController::submitCommand);
    QObject::connect(&appState, &AppState::directPairingRequested, &appController, &AppController::pairDirectNode);
    QObject::connect(&appController, &AppController::commandResultReady, &appState, &AppState::applyCommandResult);
    QObject::connect(&appController, &AppController::directPairingFinished, &appState, &AppState::applyDirectPairingResult);

    engine.rootContext()->setContextProperty(QStringLiteral("appState"), &appState);

    const QUrl url(QStringLiteral("qrc:/Main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl) {
                QCoreApplication::exit(-1);
            }
        },
        Qt::QueuedConnection);

    engine.load(url);
    appController.startMockFlow();
    return app.exec();
}

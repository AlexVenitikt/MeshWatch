import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Window 2.15
import "components"
import "themes"

Window {
    id: window
    width: Screen.width > 0 ? Screen.width : 400
    height: Screen.height > 0 ? Screen.height : 400
    visible: true
    color: "#07131c"
    title: appState.appTitle
    flags: Qt.FramelessWindowHint

    readonly property real faceSize: Math.min(width, height)
    readonly property real safeDiameter: Math.floor(faceSize * 0.84)
    readonly property real sidePadding: Math.floor(faceSize * 0.055)
    readonly property real topPadding: Math.floor(faceSize * 0.16)
    readonly property real bottomPadding: Math.floor(faceSize * 0.16)
    readonly property real topBandHeight: 34
    readonly property real navHeight: 38

    Theme {
        id: theme
    }

    property real swipeStartX: 0
    property real swipeStartY: 0

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#113249" }
            GradientStop { position: 0.45; color: "#08131d" }
            GradientStop { position: 1.0; color: "#03080d" }
        }
    }

    Rectangle {
        width: window.safeDiameter
        height: width
        radius: width / 2
        anchors.centerIn: parent
        color: "transparent"
        border.width: 1
        border.color: "#1e4f68"
        opacity: 0.35
    }

    Item {
        id: safeZone
        width: window.safeDiameter
        height: width
        anchors.centerIn: parent

        StatusChip {
            id: leftStatus
            text: appState.modeLabel
            accent: theme.accent
            width: 112
            x: 22
            y: 20
        }

        StatusChip {
            id: rightStatus
            text: appState.staleData ? "Stale" : appState.connectionLabel
            accent: appState.staleData ? theme.warning : theme.success
            width: 102
            x: safeZone.width - width - 22
            y: 20
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.leftMargin: window.sidePadding
            anchors.rightMargin: window.sidePadding
            anchors.topMargin: window.topPadding
            anchors.bottomMargin: window.bottomPadding
            spacing: 8

            Flickable {
                id: contentFlick
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                contentWidth: width
                contentHeight: screenLoader.item ? Math.max(height, screenLoader.item.height) : height
                boundsBehavior: Flickable.StopAtBounds

                Loader {
                    id: screenLoader
                    width: contentFlick.width
                    height: item ? item.height : 0
                    source: {
                        switch (appState.activeScreen) {
                        case "messages":
                            return "qrc:/screens/MessagesScreen.qml"
                        case "nodes":
                            return "qrc:/screens/NodesScreen.qml"
                        case "diagnostics":
                            return "qrc:/screens/DiagnosticsScreen.qml"
                        case "nodeDetails":
                            return "qrc:/screens/NodeDetailsScreen.qml"
                        case "settings":
                            return "qrc:/screens/SettingsScreen.qml"
                        default:
                            return "qrc:/screens/DashboardScreen.qml"
                        }
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    z: -1
                    acceptedButtons: Qt.LeftButton
                    onPressed: {
                        window.swipeStartX = mouse.x
                        window.swipeStartY = mouse.y
                    }
                    onReleased: {
                        var dx = mouse.x - window.swipeStartX
                        var dy = mouse.y - window.swipeStartY
                        if (Math.abs(dx) > 46 && Math.abs(dx) > Math.abs(dy) * 1.2) {
                            appState.navigateHorizontal(dx < 0 ? 1 : -1)
                        }
                    }
                }
            }
        }

        Item {
            id: bottomArcNav
            width: safeZone.width - 30
            height: 54
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 10

            NavButton {
                width: 60
                height: window.navHeight
                label: "Home"
                active: appState.activeScreen === "dashboard"
                x: 6
                y: 0
                onTapped: appState.navigateTo("dashboard")
            }

            NavButton {
                width: 60
                height: window.navHeight
                label: "Msg"
                active: appState.activeScreen === "messages"
                x: (bottomArcNav.width - width) / 3
                y: 14
                onTapped: appState.navigateTo("messages")
            }

            NavButton {
                width: 60
                height: window.navHeight
                label: "Nodes"
                active: appState.activeScreen === "nodes" || appState.activeScreen === "nodeDetails"
                x: ((bottomArcNav.width - width) / 3) * 2
                y: 14
                onTapped: appState.navigateTo("nodes")
            }

            NavButton {
                width: 60
                height: window.navHeight
                label: "Diag"
                active: appState.activeScreen === "diagnostics"
                x: bottomArcNav.width - width - 6
                y: 0
                onTapped: appState.navigateTo("diagnostics")
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        visible: appState && appState.modeSheetOpen
        color: "#8a000000"

        MouseArea {
            anchors.fill: parent
            onClicked: appState.closeModeSheet()
        }

        Rectangle {
            width: Math.floor(window.safeDiameter * 0.78)
            height: appState.selectingDirectNode ? 252 : 204
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            anchors.verticalCenterOffset: -18
            radius: 24
            color: "#102533"
            border.width: 1
            border.color: "#2a5d78"

            Column {
                anchors.fill: parent
                anchors.margins: 14
                spacing: 8

                Text {
                    text: appState.selectingDirectNode ? "Choose BLE node" : "Choose mode"
                    color: "#eef7fb"
                    font.pixelSize: 18
                    font.bold: true
                }

                Repeater {
                    model: appState.selectingDirectNode ? appState.availableDirectNodes : appState.availableModeOptions

                    Rectangle {
                        width: parent.width
                        height: 40
                        radius: 18
                        color: "#173241"
                        border.width: 1
                        border.color: "#2f6a87"

                        Text {
                            anchors.centerIn: parent
                            text: modelData
                            color: "#eef7fb"
                            font.pixelSize: 13
                            font.bold: true
                        }

                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                if (appState.selectingDirectNode) {
                                    appState.selectDirectNode(modelData)
                                } else {
                                    appState.selectModeOption(modelData)
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    width: parent.width
                    height: 36
                    radius: 18
                    color: "transparent"
                    border.width: 1
                    border.color: "#496879"

                    Text {
                        anchors.centerIn: parent
                        text: appState.selectingDirectNode ? "Back" : "Close"
                        color: "#8eb2c2"
                        font.pixelSize: 13
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            if (appState.selectingDirectNode) {
                                appState.selectModeOption("")
                                appState.openModeSheet()
                            } else {
                                appState.closeModeSheet()
                            }
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        visible: appState && appState.pinEntryOpen
        color: "#8a000000"

        MouseArea {
            anchors.fill: parent
        }

        Rectangle {
            width: Math.floor(window.safeDiameter * 0.74)
            height: 246
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            anchors.verticalCenterOffset: -28
            radius: 24
            color: "#102533"
            border.width: 1
            border.color: "#2a5d78"

            Column {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 4

                Text {
                    text: "Enter BLE PIN"
                    color: "#eef7fb"
                    font.pixelSize: 16
                    font.bold: true
                }

                Text {
                    text: appState.pendingPairNodeLabel
                    color: "#66d9ff"
                    font.pixelSize: 11
                    font.bold: true
                }

                Rectangle {
                    width: parent.width
                    height: 28
                    radius: 16
                    color: "#173241"
                    border.width: 1
                    border.color: "#2f6a87"

                    Text {
                        anchors.centerIn: parent
                        text: appState.pinCodeDisplay
                        color: "#eef7fb"
                        font.pixelSize: 13
                        font.bold: true
                    }
                }

                Grid {
                    width: parent.width
                    columns: 3
                    spacing: 4

                    Repeater {
                        model: [
                            "1","2","3",
                            "4","5","6",
                            "7","8","9",
                            "⌫","0","OK"
                        ]

                        Rectangle {
                            width: (parent.width - 16) / 3
                            height: 28
                            radius: 18
                            color: modelData === "OK"
                                ? (appState.canSubmitPin ? "#66d9ff" : "#24495d")
                                : "#173241"
                            border.width: 1
                            border.color: modelData === "OK" ? "#66d9ff" : "#2f6a87"

                            Text {
                                anchors.centerIn: parent
                                text: modelData
                                color: modelData === "OK" && appState.canSubmitPin ? "#061018" : "#eef7fb"
                                font.pixelSize: 13
                                font.bold: true
                            }

                            MouseArea {
                                anchors.fill: parent
                                onClicked: {
                                    if (modelData === "⌫") {
                                        appState.erasePinDigit()
                                    } else if (modelData === "OK") {
                                        appState.submitPinEntry()
                                    } else {
                                        appState.appendPinDigit(modelData)
                                    }
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    width: parent.width
                    height: 26
                    radius: 18
                    color: "transparent"
                    border.width: 1
                    border.color: "#496879"

                    Text {
                        anchors.centerIn: parent
                        text: "Cancel"
                        color: "#8eb2c2"
                        font.pixelSize: 11
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: appState.cancelPinEntry()
                    }
                }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        visible: appState && appState.pairingStatusOpen
        color: "#8a000000"

        MouseArea {
            anchors.fill: parent
        }

        Rectangle {
            width: Math.floor(window.safeDiameter * 0.74)
            height: 152
            anchors.centerIn: parent
            radius: 24
            color: "#102533"
            border.width: 1
            border.color: "#2a5d78"

            Column {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 10

                Text {
                    text: appState.pairingStatusTitle
                    color: "#eef7fb"
                    font.pixelSize: 18
                    font.bold: true
                }

                Text {
                    width: parent.width
                    wrapMode: Text.WordWrap
                    text: appState.pairingStatusMessage
                    color: "#9ec0cf"
                    font.pixelSize: 13
                }

                Rectangle {
                    width: parent.width
                    height: 36
                    radius: 18
                    color: appState.pairingBusy ? "#173241" : "transparent"
                    border.width: 1
                    border.color: appState.pairingBusy ? "#2f6a87" : "#496879"

                    Text {
                        anchors.centerIn: parent
                        text: appState.pairingBusy ? "Connecting..." : "Close"
                        color: appState.pairingBusy ? "#66d9ff" : "#8eb2c2"
                        font.pixelSize: 13
                        font.bold: appState.pairingBusy
                    }

                    MouseArea {
                        anchors.fill: parent
                        enabled: !appState.pairingBusy
                        onClicked: appState.dismissPairingStatus()
                    }
                }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        visible: appState && appState.sosConfirmOpen
        color: "#8a000000"

        MouseArea {
            anchors.fill: parent
        }

        Rectangle {
            width: Math.floor(window.safeDiameter * 0.74)
            height: 166
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            anchors.verticalCenterOffset: -18
            radius: 24
            color: "#102533"
            border.width: 1
            border.color: "#7a3a3a"

            Column {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 10

                Text {
                    text: "Confirm SOS"
                    color: "#eef7fb"
                    font.pixelSize: 18
                    font.bold: true
                }

                Text {
                    width: parent.width
                    wrapMode: Text.WordWrap
                    text: "Send SOS to " + appState.quickReplyTargetLabel + "?"
                    color: "#ffb3b3"
                    font.pixelSize: 13
                }

                Row {
                    width: parent.width
                    spacing: 8

                    Rectangle {
                        width: (parent.width - 8) / 2
                        height: 36
                        radius: 18
                        color: "transparent"
                        border.width: 1
                        border.color: "#496879"

                        Text {
                            anchors.centerIn: parent
                            text: "Cancel"
                            color: "#8eb2c2"
                            font.pixelSize: 13
                        }

                        MouseArea {
                            anchors.fill: parent
                            onClicked: appState.cancelSos()
                        }
                    }

                    Rectangle {
                        width: (parent.width - 8) / 2
                        height: 36
                        radius: 18
                        color: "#5a1d1d"
                        border.width: 1
                        border.color: "#ff6b6b"

                        Text {
                            anchors.centerIn: parent
                            text: "Send SOS"
                            color: "#eef7fb"
                            font.pixelSize: 13
                            font.bold: true
                        }

                        MouseArea {
                            anchors.fill: parent
                            onClicked: appState.confirmSos()
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        visible: appState && appState.commandStatusOpen
        color: "#70000000"

        MouseArea {
            anchors.fill: parent
            enabled: !appState.commandBusy
            onClicked: appState.dismissCommandStatus()
        }

        Rectangle {
            width: Math.floor(window.safeDiameter * 0.68)
            height: 132
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 76
            radius: 22
            color: "#102533"
            border.width: 1
            border.color: "#2a5d78"

            Column {
                anchors.fill: parent
                anchors.margins: 14
                spacing: 8

                Text {
                    text: appState.commandStatusTitle
                    color: "#eef7fb"
                    font.pixelSize: 17
                    font.bold: true
                }

                Text {
                    width: parent.width
                    wrapMode: Text.WordWrap
                    text: appState.commandStatusMessage
                    color: "#9ec0cf"
                    font.pixelSize: 12
                }

                Text {
                    text: appState.commandBusy ? "Bridge queue active" : "Tap to dismiss"
                    color: appState.commandBusy ? "#66d9ff" : "#8eb2c2"
                    font.pixelSize: 11
                }
            }
        }
    }
}

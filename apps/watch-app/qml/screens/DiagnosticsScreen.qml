import QtQuick 2.15

Item {
    id: root
    width: parent ? parent.width : 0
    height: content.height

    Column {
        id: content
        width: root.width
        spacing: 10

        Text {
            text: "Diagnostics"
            color: "#eef7fb"
            font.pixelSize: 21
            font.bold: true
        }

        Repeater {
            model: [
                "Mode  " + appState.modeValue,
                "Transport  " + (appState.modeValue === "BLE" ? "BLE" : "Companion"),
                "State  " + appState.connectionLabel,
                "State tag  " + appState.connectionStateLabel,
                "Sync age  " + appState.lastSyncLabel,
                "Recovery  " + appState.recoveryHint,
                "Target  " + (appState.quickReplyTargetLabel.length > 0 ? appState.quickReplyTargetLabel : "None"),
                "Last cmd  " + appState.diagnosticsLastCommand
            ]

            Rectangle {
                width: content.width
                height: 48
                radius: 16
                color: "#0f202b"
                border.width: 1
                border.color: "#22465a"

                Text {
                    anchors.centerIn: parent
                    text: modelData
                    color: "#eef7fb"
                    font.pixelSize: 14
                }
            }
        }

        Text {
            text: "Recent events"
            color: "#8eb2c2"
            font.pixelSize: 14
        }

        Repeater {
            model: appState.diagnosticsJournal

            Rectangle {
                width: content.width
                height: 52
                radius: 16
                color: "#0b1822"
                border.width: 1
                border.color: "#173544"

                Text {
                    anchors.fill: parent
                    anchors.margins: 10
                    text: modelData
                    color: "#cfe5ef"
                    font.pixelSize: 11
                    wrapMode: Text.WordWrap
                    maximumLineCount: 3
                    elide: Text.ElideRight
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }
    }
}

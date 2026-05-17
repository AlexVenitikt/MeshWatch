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
            text: appState.statusHeadline
            color: "#eef7fb"
            font.pixelSize: 21
            font.bold: true
            wrapMode: Text.WordWrap
            width: parent.width
        }

        Text {
            text: "Last sync " + appState.lastSyncLabel
            color: "#8eb2c2"
            font.pixelSize: 13
        }

        Row {
            width: parent.width
            spacing: 8

            Rectangle {
                width: (parent.width - 8) / 2
                height: 58
                radius: 18
                color: "#0f202b"
                border.width: 1
                border.color: "#22465a"

                Column {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 4

                    Text {
                        text: "Mode"
                        color: "#8eb2c2"
                        font.pixelSize: 11
                    }

                    Text {
                        text: appState.modeValue
                        color: "#eef7fb"
                        font.pixelSize: 15
                        font.bold: true
                    }
                }
            }

            Rectangle {
                width: (parent.width - 8) / 2
                height: 58
                radius: 18
                color: "#0f202b"
                border.width: 1
                border.color: "#22465a"

                Column {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 4

                    Text {
                        text: "Nodes"
                        color: "#8eb2c2"
                        font.pixelSize: 11
                    }

                    Text {
                        text: String(appState.nodeCount)
                        color: "#eef7fb"
                        font.pixelSize: 15
                        font.bold: true
                    }
                }
            }
        }

        Rectangle {
            width: parent.width
            height: 88
            radius: 20
            color: "#0f202b"
            border.width: 1
            border.color: "#22465a"

            Column {
                anchors.fill: parent
                anchors.margins: 14
                spacing: 5

                Text {
                    text: "Latest message"
                    color: "#8eb2c2"
                    font.pixelSize: 12
                }

                Text {
                    text: appState.latestMessageSender
                    color: "#66d9ff"
                    font.pixelSize: 11
                    font.bold: true
                }

                Text {
                    text: appState.latestMessage
                    color: "#eef7fb"
                    font.pixelSize: 14
                    font.bold: true
                    wrapMode: Text.WordWrap
                    maximumLineCount: 2
                    elide: Text.ElideRight
                    width: parent.width
                }
            }
        }

        Rectangle {
            width: parent.width
            height: 38
            radius: 18
            color: "#143041"
            border.width: 1
            border.color: "#66d9ff"

            Text {
                anchors.centerIn: parent
                text: appState.modeLabel + "  " + (appState.selectedDirectNodeLabel.length > 0 ? appState.selectedDirectNodeLabel : "Choose")
                color: "#eef7fb"
                font.pixelSize: 12
                font.bold: true
                width: parent.width - 24
                elide: Text.ElideRight
                horizontalAlignment: Text.AlignHCenter
            }

            MouseArea {
                anchors.fill: parent
                onClicked: appState.openModeSheet()
            }
        }

        Rectangle {
            visible: appState.fallbackSuggestionVisible
            width: parent.width
            height: 44
            radius: 18
            color: "#3a2b12"
            border.width: 1
            border.color: "#ffd166"

            Row {
                anchors.fill: parent
                anchors.margins: 12
                spacing: 8

                Text {
                    width: parent.width - 92
                    anchors.verticalCenter: parent.verticalCenter
                    text: "Bridge weak. Switch to Direct BLE."
                    color: "#fff1c2"
                    font.pixelSize: 11
                    wrapMode: Text.WordWrap
                }

                Rectangle {
                    width: 72
                    height: 24
                    radius: 12
                    anchors.verticalCenter: parent.verticalCenter
                    color: "#ffd166"

                    Text {
                        anchors.centerIn: parent
                        text: "Switch"
                        color: "#061018"
                        font.pixelSize: 11
                        font.bold: true
                    }
                }
            }

            MouseArea {
                anchors.fill: parent
                onClicked: appState.acceptFallbackSuggestion()
            }
        }

        Text {
            text: "Quick target  " + appState.quickReplyTargetLabel
            color: "#8eb2c2"
            font.pixelSize: 12
            width: parent.width
            elide: Text.ElideRight
        }
    }
}

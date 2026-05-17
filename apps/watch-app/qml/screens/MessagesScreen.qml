import QtQuick 2.15
import "../components"

Item {
    id: root
    width: parent ? parent.width : 0
    height: content.height

    Column {
        id: content
        width: root.width
        spacing: 10

        Text {
            text: "Messages"
            color: "#eef7fb"
            font.pixelSize: 21
            font.bold: true
        }

        Text {
            text: "Unread  " + appState.unreadCount
            color: "#66d9ff"
            font.pixelSize: 13
            font.bold: true
        }

        Repeater {
            model: appState.messageModel

            Rectangle {
                width: content.width
                height: 70
                radius: 18
                color: unread ? "#143041" : "#0f202b"
                border.width: 1
                border.color: unread ? "#66d9ff" : "#22465a"

                Column {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 5

                    Text {
                        text: sender
                        color: unread ? "#66d9ff" : "#8eb2c2"
                        font.pixelSize: 12
                        font.bold: true
                    }

                    Text {
                        text: body
                        color: "#eef7fb"
                        font.pixelSize: 14
                        font.bold: unread
                        wrapMode: Text.WordWrap
                        maximumLineCount: 2
                        elide: Text.ElideRight
                        width: parent.width
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: appState.openMessage(messageId)
                }
            }
        }

        Text {
            text: "Quick replies"
            color: "#8eb2c2"
            font.pixelSize: 14
        }

        Flow {
            width: parent.width
            spacing: 8

            Repeater {
                model: appState.quickReplies

                QuickReplyChip {
                    text: modelData
                    alert: modelData === "SOS"
                    onTapped: appState.sendQuickReply(modelData)
                }
            }
        }
    }
}

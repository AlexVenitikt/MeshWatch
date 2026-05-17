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
            text: "Nodes"
            color: "#eef7fb"
            font.pixelSize: 21
            font.bold: true
        }

        Repeater {
            model: appState.nodeModel

            Rectangle {
                width: content.width
                height: 70
                radius: 18
                color: "#0f202b"
                border.width: 1
                border.color: "#22465a"

                Row {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 10

                    Column {
                        width: content.width - 52
                        spacing: 3

                        Text {
                            text: name + (favorite ? "  *" : "")
                            color: "#eef7fb"
                            font.pixelSize: 16
                            font.bold: true
                        }

                        Text {
                            width: parent.width
                            text: roleLabel + "  " + metaLine
                            color: "#8eb2c2"
                            font.pixelSize: 12
                            elide: Text.ElideRight
                        }
                    }

                    Rectangle {
                        anchors.verticalCenter: parent.verticalCenter
                        width: 10
                        height: 10
                        radius: 5
                        color: statusColor
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: appState.selectNode(nodeId)
                }
            }
        }
    }
}

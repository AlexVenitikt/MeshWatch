import QtQuick 2.15

Rectangle {
    id: root
    property string title: ""
    property string value: ""
    property color accent: "#66d9ff"

    radius: 22
    color: "#0f202b"
    border.width: 1
    border.color: "#22465a"

    Column {
        anchors.fill: parent
        anchors.margins: 14
        spacing: 6

        Text {
            text: root.title
            color: "#8eb2c2"
            font.pixelSize: 11
        }

        Text {
            text: root.value
            color: "#eef7fb"
            font.pixelSize: 20
            font.bold: true
        }
    }
}

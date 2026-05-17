import QtQuick 2.15

Rectangle {
    id: root
    property alias text: label.text
    property color accent: "#66d9ff"

    radius: height / 2
    color: "#143041"
    border.color: accent
    border.width: 1
    implicitHeight: 30
    implicitWidth: Math.min(150, label.implicitWidth + 20)
    clip: true

    Text {
        id: label
        anchors.centerIn: parent
        color: "#eef7fb"
        font.pixelSize: 12
        font.bold: true
        elide: Text.ElideRight
        width: parent.width - 16
        horizontalAlignment: Text.AlignHCenter
    }
}

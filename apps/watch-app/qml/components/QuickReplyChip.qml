import QtQuick 2.15

Rectangle {
    id: root
    property alias text: label.text
    property bool alert: false
    signal tapped()

    radius: 18
    color: root.alert ? "#4f1b1b" : "#102533"
    border.width: 1
    border.color: root.alert ? "#ff6b6b" : "#22465a"
    implicitHeight: 32
    implicitWidth: label.implicitWidth + 18

    Text {
        id: label
        anchors.centerIn: parent
        color: "#eef7fb"
        font.pixelSize: 12
        font.bold: true
    }

    MouseArea {
        anchors.fill: parent
        onClicked: root.tapped()
    }
}

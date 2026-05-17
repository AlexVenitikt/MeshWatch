import QtQuick 2.15
import QtQuick.Layouts 1.15

Item {
    id: root
    property string label: ""
    property bool active: false
    signal tapped()

    Layout.fillWidth: true
    implicitHeight: 36

    Rectangle {
        anchors.fill: parent
        radius: height / 2
        color: root.active ? "#66d9ff" : "#102533"
        border.width: 1
        border.color: root.active ? "#66d9ff" : "#22465a"

        Text {
            anchors.centerIn: parent
            text: root.label
            color: root.active ? "#061018" : "#eef7fb"
            font.pixelSize: 11
            font.bold: true
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: root.tapped()
    }
}

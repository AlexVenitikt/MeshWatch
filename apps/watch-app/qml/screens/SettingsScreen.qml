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
            text: "Settings"
            color: "#eef7fb"
            font.pixelSize: 21
            font.bold: true
        }

        Repeater {
            model: [
                "Notifications  On",
                "Vibration  Important only",
                "Power profile  Balanced",
                "Auto-switch  Suggest direct"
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
    }
}

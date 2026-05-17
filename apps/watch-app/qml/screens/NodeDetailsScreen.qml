import QtQuick 2.15
import QtQuick.Layouts 1.15
import "../components"

ColumnLayout {
    implicitHeight: childrenRect.height
    spacing: 8

    RowLayout {
        Layout.fillWidth: true

        Text {
            text: appState.selectedNodeName
            color: "#eef7fb"
            font.pixelSize: 22
            font.bold: true
            Layout.fillWidth: true
            elide: Text.ElideRight
        }

        StatusChip {
            text: appState.selectedNodeFavorite ? "Fav" : "Node"
            accent: appState.selectedNodeFavorite ? "#ffd166" : "#66d9ff"

            MouseArea {
                anchors.fill: parent
                onClicked: appState.toggleSelectedNodeFavorite()
            }
        }
    }

    Text {
        text: appState.selectedNodeRole
        color: "#8eb2c2"
        font.pixelSize: 13
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 8

        NavButton {
            Layout.fillWidth: true
            label: "Refresh"
            active: false
            onTapped: appState.requestSelectedNodeDetails()
        }

        NavButton {
            Layout.fillWidth: true
            label: "Telemetry"
            active: false
            onTapped: appState.requestSelectedNodeTelemetry()
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 8

        MetricCard {
            Layout.fillWidth: true
            Layout.preferredHeight: 68
            title: "Battery"
            value: appState.selectedNodeBattery
        }

        MetricCard {
            Layout.fillWidth: true
            Layout.preferredHeight: 68
            title: "Hops"
            value: appState.selectedNodeHops
        }
    }

    Rectangle {
        Layout.fillWidth: true
        Layout.preferredHeight: 92
        radius: 22
        color: "#0f202b"
        border.width: 1
        border.color: "#22465a"

        Column {
            anchors.fill: parent
            anchors.margins: 12
            spacing: 5

            Text {
                text: "Last heard  " + appState.selectedNodeLastHeard
                color: "#eef7fb"
                font.pixelSize: 13
                font.bold: true
            }

            Text {
                text: appState.selectedNodeSignal
                color: "#8eb2c2"
                font.pixelSize: 12
            }

            Text {
                text: "Position  " + appState.selectedNodePosition
                color: "#8eb2c2"
                font.pixelSize: 12
                wrapMode: Text.WordWrap
                maximumLineCount: 2
                elide: Text.ElideRight
            }
        }
    }

    NavButton {
        label: "Back to nodes"
        active: false
        onTapped: appState.navigateTo("nodes")
    }
}

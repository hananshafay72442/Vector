import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vector

Page {
    id: root

    required property var auth
    required property var dashboardModel
    required property var colors

    background: Rectangle { color: root.colors.canvas }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 26
        spacing: 18

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 4

            Label {
                text: qsTr("Dashboard")
                color: root.colors.text
                font.pixelSize: 28
                font.weight: Font.DemiBold
            }

            Label {
                Layout.fillWidth: true
                text: qsTr("Welcome back, %1").arg(root.auth.currentUserName)
                color: root.colors.muted
                font.pixelSize: 14
                elide: Text.ElideRight
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            SummaryCard {
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                colors: root.colors
                title: qsTr("Total satellites")
                value: root.dashboardModel.totalSatellites
            }

            SummaryCard {
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                colors: root.colors
                title: qsTr("Active satellites")
                value: root.dashboardModel.activeSatellites
            }

            SummaryCard {
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                colors: root.colors
                title: qsTr("Pending alerts")
                value: root.dashboardModel.pendingAlerts
                valueColor: value > 0 ? root.colors.warning : root.colors.text
            }
        }

        Item {
            Layout.fillHeight: true
        }
    }
}
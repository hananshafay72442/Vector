import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vector

Page {
    id: root

    required property var auth
    required property var dashboardModel
    required property var satelliteModel

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 20

        RowLayout {
            Layout.fillWidth: true

            Label {
                Layout.fillWidth: true
                text: qsTr("Welcome back, %1").arg(root.auth.currentUserName)
                font.pixelSize: 26
                font.bold: true
                elide: Text.ElideRight
            }

            Button {
                text: qsTr("Log out")
                onClicked: root.auth.logout()
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            SummaryCard {
                Layout.fillWidth: true
                title: qsTr("Total satellites")
                value: root.dashboardModel.totalSatellites
            }

            SummaryCard {
                Layout.fillWidth: true
                title: qsTr("Active satellites")
                value: root.dashboardModel.activeSatellites
            }

            SummaryCard {
                Layout.fillWidth: true
                title: qsTr("Pending alerts")
                value: root.dashboardModel.pendingAlerts
            }
        }

        SatellitePanel {
            Layout.fillWidth: true
            satelliteModel: root.satelliteModel
        }

        Item {
            Layout.fillHeight: true
        }
    }
}
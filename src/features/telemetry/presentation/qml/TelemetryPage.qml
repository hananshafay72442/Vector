import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Page {
    id: root

    required property var satelliteModel
    required property var telemetryModel

    readonly property var satellites: satelliteModel.satellites
    readonly property string selectedId:
        satelliteCombo.currentIndex >= 0 &&
        satelliteCombo.currentIndex < root.satellites.length
        ? root.satellites[satelliteCombo.currentIndex].catalogId
        : ""

    readonly property var alert: telemetryModel.nextAlert

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 20

        Label {
            text: "Telemetry"
            font.pixelSize: 26
            font.bold: true
        }

        GroupBox {
            title: "Signal Simulator"
            Layout.fillWidth: true

            contentItem: ColumnLayout {
                spacing: 12

                Label {
                    text: "Select Satellite"
                }

                ComboBox {
                    id: satelliteCombo

                    Layout.fillWidth: true
                    model: root.satellites
                    textRole: "name"
                    valueRole: "catalogId"
                }

                Label {
                    visible: root.selectedId !== ""

                    text: "Signal Status: " +
                          (root.telemetryModel.signalReadings[root.selectedId]
                           || "No reading yet")
                }

                Label {
                    visible: root.satellites.length === 0
                    text: "Please add a satellite first."
                }

                RowLayout {
                    Button {
                        text: "Simulate Signal Loss"
                        enabled: root.selectedId !== ""
                        onClicked: root.telemetryModel.simulateSignalLoss(root.selectedId)
                    }

                    Button {
                        text: "Simulate Signal Restored"
                        enabled: root.selectedId !== ""
                        onClicked: root.telemetryModel.simulateSignalRestored(root.selectedId)
                    }
                }
            }
        }

        GroupBox {
            title: "Pending Alerts"
            Layout.fillWidth: true

            contentItem: ColumnLayout {
                spacing: 10

                Label {
                    text: "Total Alerts: " + root.telemetryModel.pendingAlertCount
                    font.bold: true
                    font.pixelSize: 16
                }

                Label {
                    visible: root.telemetryModel.pendingAlertCount === 0
                    text: "No pending alerts."
                }

                ColumnLayout {
                    visible: root.telemetryModel.pendingAlertCount > 0
                    spacing: 8

                    Label {
                        text: "Satellite: " + (root.alert.satelliteName || "")
                    }

                    Label {
                        text: "Catalog ID: " + (root.alert.catalogId || "")
                    }

                    Label {
                        text: "Event: " + (root.alert.eventName || "")
                    }

                    Label {
                        text: "Severity: " + (root.alert.severity || "")
                        color: root.alert.severity === "Critical" ? "#dc2626" : palette.text
                        font.bold: true
                    }

                    Label {
                        text: "Time: " + (root.alert.createdAt || "")
                    }

                    Button {
                        text: "Acknowledge Alert"
                        onClicked: root.telemetryModel.acknowledgeNextAlert()
                    }
                }
            }
        }

        Item {
            Layout.fillHeight: true
        }
    }
}
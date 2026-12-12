import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Page {
    id: root

    required property var satelliteModel
    required property var telemetryModel

    readonly property var satellites: satelliteModel.satellites.filter(record => record.active)
    readonly property var selectedSatellite:
        satelliteCombo.currentIndex >= 0 && satelliteCombo.currentIndex < satellites.length
        ? satellites[satelliteCombo.currentIndex]
        : null
    readonly property var reading:
        selectedSatellite ? telemetryModel.readings[selectedSatellite.catalogId] : null
    readonly property var alert: telemetryModel.nextAlert

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        Label {
            text: qsTr("Telemetry")
            font.pixelSize: 26
            font.bold: true
        }

        GroupBox {
            title: qsTr("Satellite status")
            Layout.fillWidth: true

            contentItem: ColumnLayout {
                spacing: 8

                ComboBox {
                    id: satelliteCombo

                    visible: root.satellites.length > 0
                    Layout.fillWidth: true
                    model: root.satellites.map(record => record.catalogId + " · " + record.name)
                }

                Label {
                    visible: root.satellites.length === 0
                    text: qsTr("Add or activate a satellite to monitor it.")
                }

                Label {
                    visible: root.selectedSatellite !== null
                    text: root.selectedSatellite && root.selectedSatellite.lastChargedOn
                          ? qsTr("Last charged: %1").arg(root.selectedSatellite.lastChargedOn)
                          : qsTr("Last charged: Unknown")
                }

                Label {
                    visible: root.selectedSatellite !== null
                    text: root.reading && root.reading.batteryPercent >= 0
                          ? qsTr("Estimated battery: %1%").arg(root.reading.batteryPercent)
                          : qsTr("Estimated battery: Unknown")
                }

                Label {
                    visible: root.selectedSatellite !== null
                    text: qsTr("Demo signal: %1").arg(root.reading
                          ? (root.reading.signalOnline ? qsTr("Online") : qsTr("Offline"))
                          : qsTr("Waiting for reading"))
                }
            }
        }

        GroupBox {
            title: qsTr("Pending alerts (%1)").arg(root.telemetryModel.pendingAlertCount)
            Layout.fillWidth: true

            contentItem: ColumnLayout {
                spacing: 8

                Label {
                    visible: root.telemetryModel.pendingAlertCount === 0
                    text: qsTr("No pending alerts.")
                }

                ColumnLayout {
                    visible: root.telemetryModel.pendingAlertCount > 0
                    Layout.fillWidth: true

                    Label {
                        text: qsTr("%1 · %2").arg(root.alert.severity || "").arg(root.alert.eventName || "")
                        font.bold: true
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                    }

                    Label {
                        text: qsTr("%1 · %2").arg(root.alert.catalogId || "").arg(root.alert.satelliteName || "")
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                    }

                    Label {
                        text: root.alert.createdAt || ""
                    }

                    Button {
                        text: qsTr("Acknowledge alert")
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
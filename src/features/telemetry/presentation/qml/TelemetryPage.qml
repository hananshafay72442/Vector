pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Templates as T
import Vector

Page {
    id: root

    required property var satelliteModel
    required property var telemetryModel
    required property var colors

    readonly property var satellites: satelliteModel.satellites.filter(record => record.active)
    readonly property var selectedSatellite:
        satelliteCombo.currentIndex >= 0 && satelliteCombo.currentIndex < satellites.length
        ? satellites[satelliteCombo.currentIndex]
        : null
    readonly property var reading:
        selectedSatellite ? telemetryModel.readings[selectedSatellite.catalogId] : null
    readonly property int batteryPercent: reading ? reading.batteryPercent : -1
    readonly property var alert: telemetryModel.nextAlert
    readonly property int pendingCount: telemetryModel.pendingAlertCount

    background: Rectangle { color: root.colors.canvas }

    component TelemetryCard: T.Frame {
        Layout.fillWidth: true
        implicitHeight: implicitContentHeight + topPadding + bottomPadding
        padding: 16

        background: Rectangle {
            radius: 10
            color: root.colors.surface
            border.color: root.colors.border
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 26
        spacing: 18

        Label {
            text: qsTr("Telemetry")
            color: root.colors.text
            font.pixelSize: 28
            font.weight: Font.DemiBold
        }

        TelemetryCard {
            contentItem: ColumnLayout {
                spacing: 10

                Label {
                    text: qsTr("Satellite status")
                    color: root.colors.text
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }

                ComboBox {
                    id: satelliteCombo

                    visible: root.satellites.length > 0
                    Layout.fillWidth: true
                    model: root.satellites.map(record => record.catalogId + " · " + record.name)
                    Accessible.name: qsTr("Satellite")
                }

                Label {
                    visible: root.satellites.length === 0
                    text: qsTr("Add or activate a satellite to monitor it.")
                    color: root.colors.muted
                }

                RowLayout {
                    visible: root.selectedSatellite !== null
                    Layout.fillWidth: true
                    spacing: 20

                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 1
                        spacing: 5

                        Label {
                            text: qsTr("Estimated battery")
                            color: root.colors.muted
                        }

                        Label {
                            text: root.batteryPercent >= 0
                                ? qsTr("%1%").arg(root.batteryPercent)
                                : qsTr("Unknown")
                            color: root.batteryPercent >= 0 && root.batteryPercent <= 15
                                ? root.colors.warning : root.colors.text
                            font.pixelSize: 22
                            font.weight: Font.DemiBold
                        }

                        Rectangle {
                            visible: root.batteryPercent >= 0
                            Layout.fillWidth: true
                            Layout.preferredHeight: 5
                            radius: 2.5
                            color: root.colors.border

                            Rectangle {
                                width: parent.width * Math.max(0, root.batteryPercent) / 100
                                height: parent.height
                                radius: 2.5
                                color: root.batteryPercent <= 15 ? root.colors.warning : root.colors.accent
                            }
                        }

                        Label {
                            Layout.fillWidth: true
                            text: root.selectedSatellite && root.selectedSatellite.lastChargedOn
                                ? qsTr("Last charged: %1").arg(root.selectedSatellite.lastChargedOn)
                                : qsTr("Last charged: Unknown")
                            color: root.colors.muted
                            wrapMode: Text.WordWrap
                        }
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 1
                        Layout.alignment: Qt.AlignTop
                        spacing: 5

                        Label {
                            text: qsTr("Demo signal")
                            color: root.colors.muted
                        }

                        Label {
                            text: root.reading
                                ? (root.reading.signalOnline ? qsTr("Online") : qsTr("Offline"))
                                : qsTr("Waiting for reading")
                            color: root.reading
                                ? (root.reading.signalOnline ? root.colors.positive : root.colors.danger)
                                : root.colors.text
                            font.pixelSize: 22
                            font.weight: Font.DemiBold
                        }
                    }
                }
            }
        }

        TelemetryCard {
            contentItem: ColumnLayout {
                spacing: 8

                Label {
                    text: qsTr("Pending alerts (%1)").arg(root.pendingCount)
                    color: root.colors.text
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }

                Label {
                    visible: root.pendingCount === 0
                    text: qsTr("No pending alerts.")
                    color: root.colors.muted
                }

                ColumnLayout {
                    visible: root.pendingCount > 0
                    Layout.fillWidth: true
                    spacing: 6

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("%1 · %2").arg(root.alert.severity || "").arg(root.alert.eventName || "")
                        color: root.alert.severity === "Critical" ? root.colors.danger
                            : root.alert.severity === "Warning" ? root.colors.warning : root.colors.accent
                        font.weight: Font.DemiBold
                        wrapMode: Text.WordWrap
                    }

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("%1 · %2").arg(root.alert.catalogId || "").arg(root.alert.satelliteName || "")
                        color: root.colors.text
                        wrapMode: Text.WordWrap
                    }

                    Label {
                        text: root.alert.createdAt || ""
                        color: root.colors.muted
                    }

                    RippleButton {
                        Layout.topMargin: 3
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
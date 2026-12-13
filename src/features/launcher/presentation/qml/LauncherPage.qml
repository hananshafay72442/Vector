pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vector

Page {
    id: page

    required property var launchModel
    required property var colors

    readonly property var flight: launchModel.flight
    readonly property bool flying: flight.active === true
    readonly property var phases: [qsTr("Countdown"), qsTr("Ascent"),
                                   qsTr("Stage separation"), qsTr("Deployment")]

    background: Rectangle { color: page.colors.canvas }

    ScrollView {
        id: scroll

        anchors.fill: parent
        contentWidth: availableWidth
        contentHeight: content.implicitHeight + 40
        clip: true

        ColumnLayout {
            id: content

            width: scroll.availableWidth - 40
            x: 20
            y: 20
            spacing: 12

            Label {
                text: qsTr("Satellite Launcher")
                font.pixelSize: 26
                font.weight: Font.DemiBold
            }

            RowLayout {
                Layout.fillWidth: true

                TextField {
                    id: nameField

                    Layout.fillWidth: true
                    placeholderText: qsTr("Satellite name")
                    Accessible.name: qsTr("Satellite name")
                    maximumLength: 80
                    onAccepted: addButton.clicked()
                }

                ComboBox {
                    id: orbitField

                    Accessible.name: qsTr("Destination orbit")
                    model: ["LEO", "MEO", "GEO"]
                }

                ComboBox {
                    id: priorityField

                    Accessible.name: qsTr("Launch priority")
                    model: [qsTr("Normal"), qsTr("High"), qsTr("Urgent")]
                }

                RippleButton {
                    id: addButton

                    text: qsTr("Add to queue")
                    onClicked: {
                        formError.text = page.launchModel.schedule(
                            nameField.text, orbitField.currentIndex, priorityField.currentIndex)
                        if (formError.text === "")
                            nameField.clear()
                    }
                }
            }

            Label {
                id: formError

                visible: text !== ""
                color: page.colors.danger
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 175
                radius: 8
                color: page.colors.surface
                border.color: page.colors.border
                clip: true

                Canvas {
                    anchors.fill: parent
                    anchors.margins: 10

                    readonly property real progress: page.launchModel.motion
                    onProgressChanged: requestPaint()

                    onPaint: {
                        const ctx = getContext("2d")
                        const x = width * (0.24 + 0.14 * progress)
                        const y = height - 32 - Math.min(progress, 2) * 41

                        ctx.clearRect(0, 0, width, height)
                        ctx.fillStyle = page.colors.border
                        ctx.fillRect(0, height - 8, width, 2)

                        ctx.fillStyle = page.colors.accent
                        ctx.beginPath()
                        ctx.moveTo(x, y - 21)
                        ctx.lineTo(x + 7, y - 10)
                        ctx.lineTo(x + 7, y + 6)
                        ctx.lineTo(x - 7, y + 6)
                        ctx.lineTo(x - 7, y - 10)
                        ctx.closePath()
                        ctx.fill()

                        if (progress > 0 && progress < 1) {
                            ctx.fillStyle = "#dd7744"
                            ctx.fillRect(x - 3, y + 6, 6, 9)
                        }

                        if (progress >= 1 && progress < 2) {
                            ctx.fillStyle = page.colors.muted
                            ctx.fillRect(width * 0.38 - 5, height - 73 + (progress - 1) * 45, 10, 9)
                        }

                        if (progress >= 2) {
                            const satelliteX = x + 14 + (progress - 2) * 45
                            const satelliteY = y - (progress - 2) * 12
                            ctx.fillStyle = page.colors.accent
                            ctx.fillRect(satelliteX, satelliteY, 26, 6)
                            ctx.fillStyle = page.colors.text
                            ctx.fillRect(satelliteX + 10, satelliteY - 3, 6, 12)
                        }
                    }
                }

                Label {
                    anchors.top: parent.top
                    anchors.left: parent.left
                    anchors.margins: 12
                    width: parent.width - 24
                    elide: Text.ElideRight
                    text: page.flight.name || qsTr("Launch simulation")
                    font.weight: Font.DemiBold
                }
            }

            RowLayout {
                Layout.fillWidth: true

                RippleButton {
                    visible: !page.flying
                    enabled: page.launchModel.queue.length > 0
                    text: qsTr("Start next")
                    onClicked: page.launchModel.start()
                }

                RippleButton {
                    visible: page.flying
                    text: page.flight.paused ? qsTr("Resume") : qsTr("Pause")
                    onClicked: page.flight.paused ? page.launchModel.resume() : page.launchModel.pause()
                }

                RippleButton {
                    visible: page.flying
                    variant: RippleButton.Danger
                    text: qsTr("Abort")
                    onClicked: page.launchModel.abort()
                }

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: {
                        if (!page.flying)
                            return page.flight.detail || qsTr("Ready")
                        if (page.flight.paused)
                            return qsTr("Paused")
                        if (page.flight.phase === 0)
                            return qsTr("Launching in %1 s").arg(page.launchModel.countdown)
                        return page.phases[page.flight.phase]
                    }
                }
            }

            Label {
                text: qsTr("Launch queue")
                font.pixelSize: 17
                font.weight: Font.DemiBold
            }

            Label {
                visible: page.launchModel.queue.length === 0
                text: qsTr("No launches scheduled.")
                color: page.colors.muted
            }

            Repeater {
                model: page.launchModel.queue

                RowLayout {
                    id: queued

                    required property var modelData
                    Layout.fillWidth: true

                    Label {
                        Layout.fillWidth: true
                        elide: Text.ElideRight
                        text: qsTr("%1 · %2 · %3").arg(queued.modelData.name)
                            .arg(queued.modelData.orbit).arg(queued.modelData.priority)
                    }

                    RippleButton {
                        variant: RippleButton.Secondary
                        text: qsTr("Prioritize")
                        onClicked: page.launchModel.prioritize(queued.modelData.id)
                    }

                    RippleButton {
                        variant: RippleButton.Danger
                        text: qsTr("Cancel")
                        onClicked: page.launchModel.cancel(queued.modelData.id)
                    }
                }
            }

            Label {
                text: qsTr("Launch history")
                font.pixelSize: 17
                font.weight: Font.DemiBold
            }

            Label {
                visible: page.launchModel.history.length === 0
                text: qsTr("No launch outcomes yet.")
                color: page.colors.muted
            }

            Repeater {
                model: page.launchModel.history

                Label {
                    id: result

                    required property var modelData
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: qsTr("%1 · %2 · %3").arg(result.modelData.name)
                        .arg(result.modelData.status).arg(result.modelData.detail)
                }
            }
        }
    }
}
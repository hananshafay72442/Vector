pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Effects
import QtQuick.Templates as T

T.Button {
    id: control

    enum Variant { Primary, Secondary, Quiet, Danger }

    property int variant: RippleButton.Primary
    property color accent: {
        switch (variant) {
        case RippleButton.Primary: return palette.highlight
        case RippleButton.Quiet: return "transparent"
        default: return palette.button
        }
    }
    property color rippleColor: {
        switch (variant) {
        case RippleButton.Primary: return "#4035a8"
        case RippleButton.Danger: return "#fbe9ed"
        default: return "#eeedf9"
        }
    }
    property color labelColor: {
        switch (variant) {
        case RippleButton.Primary: return palette.highlightedText
        case RippleButton.Quiet: return palette.highlight
        case RippleButton.Danger: return "#a42939"
        default: return palette.buttonText
        }
    }
    property color focusColor: palette.highlight
    property int labelAlignment: Text.AlignHCenter

    readonly property bool outlined: variant === RippleButton.Secondary || variant === RippleButton.Danger
    readonly property bool effectsAvailable: GraphicsInfo.api !== GraphicsInfo.Software
    readonly property real diameter: 2 * Math.hypot(width, height)
    readonly property bool filled: enabled && (hovered || down || visualFocus)
    property real originX: width / 2
    property real originY: height / 2

    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: variant === RippleButton.Primary ? 44 : 34
    horizontalPadding: variant === RippleButton.Primary ? 14 : 11
    verticalPadding: 4
    font.pixelSize: 14
    font.weight: Font.DemiBold
    hoverEnabled: true
    focusPolicy: Qt.StrongFocus
    opacity: enabled ? 1 : 0.55
    scale: down ? 0.98 : 1

    Behavior on scale {
        NumberAnimation { duration: 120 }
    }

    HoverHandler {
        enabled: control.enabled
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad
        cursorShape: Qt.PointingHandCursor
        onHoveredChanged: {
            if (hovered) {
                control.originX = point.position.x
                control.originY = point.position.y
            }
        }
    }

    onPressed: {
        originX = pressX
        originY = pressY
    }

    onVisualFocusChanged: {
        if (visualFocus) {
            originX = width / 2
            originY = height / 2
        }
    }

    background: Rectangle {
        radius: 7
        color: !control.effectsAvailable && control.filled ? control.rippleColor : control.accent

        layer.enabled: control.effectsAvailable
        layer.effect: MultiEffect {
            maskEnabled: true
            maskSource: roundedMask
        }

        Rectangle {
            visible: control.effectsAvailable
            width: control.diameter
            height: width
            radius: width / 2
            x: control.originX - width / 2
            y: control.originY - height / 2
            color: control.rippleColor
            scale: control.filled ? 1 : 0

            Behavior on scale {
                NumberAnimation { duration: 420; easing.type: Easing.OutCubic }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        radius: 7
        color: "transparent"
        border.color: control.variant === RippleButton.Danger ? "#e4c8cd" : control.palette.mid
        visible: control.outlined
    }

    Rectangle {
        id: roundedMask

        anchors.fill: parent
        radius: 7
        color: "white"
        visible: false
        layer.enabled: control.effectsAvailable
    }

    contentItem: Text {
        text: control.text
        color: control.labelColor
        font: control.font
        horizontalAlignment: control.labelAlignment
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }

    Rectangle {
        anchors.fill: parent
        anchors.margins: -2
        radius: 9
        color: "transparent"
        border.width: 2
        border.color: control.focusColor
        visible: control.visualFocus
    }
}
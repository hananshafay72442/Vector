import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Templates as T

T.Frame {
    id: card

    required property var colors
    required property string title
    required property int value
    property color valueColor: colors.text

    implicitHeight: implicitContentHeight + topPadding + bottomPadding
    padding: 16

    background: Rectangle {
        radius: 10
        color: card.colors.surface
        border.color: card.colors.border
    }

    contentItem: ColumnLayout {
        spacing: 8

        Label {
            Layout.fillWidth: true
            text: card.title
            color: card.colors.muted
            font.pixelSize: 13
            wrapMode: Text.WordWrap
        }

        Label {
            text: String(card.value)
            color: card.valueColor
            font.pixelSize: 32
            font.weight: Font.DemiBold
        }
    }
}
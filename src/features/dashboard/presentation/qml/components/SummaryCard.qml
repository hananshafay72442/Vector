import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Frame {
    id: card

    required property string title
    required property int value

    padding: 16

    ColumnLayout {
        anchors.fill: parent
        spacing: 6

        Label {
            text: card.title
        }

        Label {
            text: String(card.value)
            font.pixelSize: 30
            font.bold: true
        }
    }
}
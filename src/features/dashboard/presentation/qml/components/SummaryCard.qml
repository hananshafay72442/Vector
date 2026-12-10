import QtQuick
import QtQuick.Layouts

Rectangle
{
    id: root

    property string title: ""
    property string value: ""

    color: "transparent"
    border.color: "#cccccc"
    border.width: 1
    radius: 6
    implicitWidth: layout.implicitWidth + 24
    implicitHeight: layout.implicitHeight + 24

    ColumnLayout
    {
        id: layout
        anchors.fill: parent
        anchors.margins: 12
        spacing: 4

        Text
        {
            id: heading
            text: root.title
        }

        Text
        {
            id: total
            text: root.value
        }
    }
}

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vector

Page
{
    id: dashboard

    required property var auth

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins: 24

        RowLayout
        {
            Layout.fillWidth: true

            Text
            {
                id: welcomeText
                text: qsTr("Welcome Back, %1").arg(dashboard.auth.currentUserName)
            }

            Item { Layout.fillWidth: true }

            Button
            {
                id: logout
                text: qsTr("Logout")

                onClicked: dashboard.auth.logout()

                contentItem: Text
                {
                    text: logout.text
                    color: "white"
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                background: Rectangle
                {
                    implicitWidth: 90
                    implicitHeight: 36
                    radius: 6
                    color: logout.down ? "#b71c1c"
                         : logout.hovered ? "#e53935"
                         : "#d32f2f"
                    border.color: "#8e0000"
                    border.width: 1
                }
            }
        }

        RowLayout
        {
            SummaryCard
            {
                title: "Tot2al Satellites"
                value: "0 Satellites"
            }

            SummaryCard
            {
                title: "Active Satellites"
                value: "0 Satellites"
            }

            SummaryCard
            {
                title: "Alert"
                value: "0 alerts"
            }
        }
    }
}
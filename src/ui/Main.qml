import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vector

ApplicationWindow {
    id: root

    required property var auth
    required property var dashboardModel
    required property var satelliteModel
    required property var telemetryModel
    required property var launchModel

    width: 1100
    height: 700
    minimumWidth: 800
    minimumHeight: 600

    visible: true
    title: qsTr("Satellite Management System")

    color: workspaceColors.canvas
    palette.window: workspaceColors.canvas
    palette.windowText: workspaceColors.text
    palette.base: workspaceColors.surface
    palette.alternateBase: workspaceColors.canvas
    palette.text: workspaceColors.text
    palette.placeholderText: workspaceColors.muted
    palette.button: workspaceColors.surface
    palette.buttonText: workspaceColors.text
    palette.highlight: workspaceColors.accent
    palette.highlightedText: "#ffffff"
    palette.mid: workspaceColors.border

    QtObject {
        id: workspaceColors

        readonly property color canvas: "#f6f7fa"
        readonly property color surface: "#ffffff"
        readonly property color border: "#dde2ea"
        readonly property color text: "#192133"
        readonly property color muted: "#566277"
        readonly property color accent: "#5145c5"
        readonly property color positive: "#176749"
        readonly property color warning: "#865105"
        readonly property color danger: "#a42939"
    }

    component SidebarButton: RippleButton {
        id: navButton

        Layout.fillWidth: true
        implicitHeight: 42
        leftPadding: 15
        variant: RippleButton.Quiet
        labelAlignment: Text.AlignLeft
        accent: highlighted ? "#edeafd" : "transparent"
        rippleColor: highlighted ? "#e0dbfb" : "#f0eefb"
        labelColor: highlighted ? workspaceColors.accent : workspaceColors.text
        font.weight: highlighted ? Font.DemiBold : Font.Medium
        Accessible.description: highlighted ? qsTr("Current page") : ""

        Rectangle {
            visible: navButton.highlighted
            width: 3
            height: 16
            radius: 1.5
            anchors.left: parent.left
            anchors.leftMargin: 5
            anchors.verticalCenter: parent.verticalCenter
            color: workspaceColors.accent
        }
    }

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: loginPageComponent
    }

    Component {
        id: loginPageComponent

        LoginPage {
            auth: root.auth

            onRegistrationRequested: {
                stackView.push(registrationPageComponent)
            }
        }
    }

    Component {
        id: registrationPageComponent

        RegistrationPage {
            auth: root.auth

            onLoginRequested: {
                stackView.pop()
            }
        }
    }

    Component {
        id: workspaceComponent

        Page {
            background: Rectangle { color: workspaceColors.canvas }

            RowLayout {
                anchors.fill: parent
                spacing: 0

                Rectangle {
                    Layout.preferredWidth: 184
                    Layout.fillHeight: true
                    color: workspaceColors.surface

                    Rectangle {
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        anchors.right: parent.right
                        width: 1
                        color: workspaceColors.border
                    }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 6

                        Label {
                            Layout.fillWidth: true
                            Layout.leftMargin: 14
                            Layout.topMargin: 8
                            Layout.bottomMargin: 16
                            text: qsTr("Vector")
                            color: workspaceColors.text
                            font.pixelSize: 23
                            font.weight: Font.DemiBold
                        }

                        SidebarButton {
                            text: qsTr("Dashboard")
                            highlighted: pages.currentIndex === 0
                            onClicked: pages.currentIndex = 0
                        }

                        SidebarButton {
                            text: qsTr("Satellites")
                            highlighted: pages.currentIndex === 1
                            onClicked: pages.currentIndex = 1
                        }

                        SidebarButton {
                            text: qsTr("Telemetry")
                            highlighted: pages.currentIndex === 2
                            onClicked: pages.currentIndex = 2
                        }

                        SidebarButton {
                            text: qsTr("Satellite Launcher")
                            highlighted: pages.currentIndex === 3
                            onClicked: pages.currentIndex = 3
                        }

                        Item {
                            Layout.fillHeight: true
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.leftMargin: 6
                            Layout.rightMargin: 6
                            Layout.bottomMargin: 3
                            implicitHeight: 1
                            color: workspaceColors.border
                        }

                        RippleButton {
                            Layout.fillWidth: true
                            implicitHeight: 42
                            variant: RippleButton.Quiet
                            labelAlignment: Text.AlignLeft
                            labelColor: workspaceColors.muted
                            text: qsTr("Log out")
                            onClicked: root.auth.logout()
                        }
                    }
                }

                StackLayout {
                    id: pages
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    currentIndex: 0

                    DashboardPage {
                        auth: root.auth
                        dashboardModel: root.dashboardModel
                        colors: workspaceColors
                    }

                    Page {
                        background: Rectangle { color: workspaceColors.canvas }

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 26
                            spacing: 18

                            Label {
                                text: qsTr("Satellites")
                                color: workspaceColors.text
                                font.pixelSize: 28
                                font.weight: Font.DemiBold
                            }

                            SatellitePanel {
                                Layout.fillWidth: true
                                satelliteModel: root.satelliteModel
                                colors: workspaceColors
                            }
                        }
                    }

                    TelemetryPage {
                        satelliteModel: root.satelliteModel
                        telemetryModel: root.telemetryModel
                        colors: workspaceColors
                    }

                    LauncherPage {
                        launchModel: root.launchModel
                        colors: workspaceColors
                    }
                }
            }
        }
    }

    Connections {
        target: root.auth

        function onRegistrationSucceeded() {
            stackView.pop()
        }

        function onAuthenticationSucceeded() {
            stackView.replace(workspaceComponent)
        }

        function onLoggedOut() {
            stackView.replace(loginPageComponent)
        }
    }
}
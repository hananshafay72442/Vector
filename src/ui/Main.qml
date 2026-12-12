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

    width: 1100
    height: 700
    minimumWidth: 800
    minimumHeight: 600

    visible: true
    title: qsTr("Satellite Management System")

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
            RowLayout {
                anchors.fill: parent
                spacing: 0

                Frame {
                    Layout.preferredWidth: 160
                    Layout.fillHeight: true
                    padding: 12

                    ColumnLayout {
                        anchors.fill: parent
                        spacing: 8

                        Button {
                            Layout.fillWidth: true
                            text: qsTr("Dashboard")
                            highlighted: pages.currentIndex === 0
                            onClicked: pages.currentIndex = 0
                        }

                        Button {
                            Layout.fillWidth: true
                            text: qsTr("Satellites")
                            highlighted: pages.currentIndex === 1
                            onClicked: pages.currentIndex = 1
                        }

                        Button {
                            Layout.fillWidth: true
                            text: qsTr("Telemetry")
                            highlighted: pages.currentIndex === 2
                            onClicked: pages.currentIndex = 2
                        }

                        Item {
                            Layout.fillHeight: true
                        }

                        Button {
                            Layout.fillWidth: true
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
                    }

                    Page {
                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 24
                            spacing: 20

                            Label {
                                text: qsTr("Satellites")
                                font.pixelSize: 26
                                font.bold: true
                            }

                            SatellitePanel {
                                Layout.fillWidth: true
                                satelliteModel: root.satelliteModel
                            }

                            Item {
                                Layout.fillHeight: true
                            }
                        }
                    }

                    TelemetryPage {
                        satelliteModel: root.satelliteModel
                        telemetryModel: root.telemetryModel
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
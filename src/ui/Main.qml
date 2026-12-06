import QtQuick
import QtQuick.Controls
import QtQuick.Layoutsdddd

ApplicationWindow {
    id: root

    required property var auth

    width: 1100
    height: 700
    minimumWidth: 800
    minimumHeight: 600

    visible: true
    title: "Satellite Management System"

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
        id: authenticatedPageComponent

        Page {
            ColumnLayout {
                anchors.centerIn: parent
                spacing: 16

                Label {
                    text: "Welcome, " + root.auth.currentUserName
                    font.pixelSize: 26
                }

                Label {
                    text: "Authentication successful!"
                }

                Button {
                    text: "Log out"

                    onClicked: root.auth.logout()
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
            stackView.replace(authenticatedPageComponent)
        }

        function onLoggedOut() {
            stackView.replace(loginPageComponent)
        }
    }
}
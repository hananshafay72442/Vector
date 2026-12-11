import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vector

ApplicationWindow {
    id: root

    required property var auth
    required property var dashboardModel
    required property var satelliteModel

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
        id: dashboardPageComponent

        DashboardPage {
            auth: root.auth
            dashboardModel: root.dashboardModel
            satelliteModel: root.satelliteModel
        }
    }

    Connections {
        target: root.auth

        function onRegistrationSucceeded() {
            stackView.pop()
        }

        function onAuthenticationSucceeded() {
            stackView.replace(dashboardPageComponent)
        }

        function onLoggedOut() {
            stackView.replace(loginPageComponent)
        }
    }
}
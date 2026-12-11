import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Page
{
    id: root

    required property var auth

    signal registrationRequested()

    ColumnLayout {
        anchors.centerIn: parent
        width: 350
        spacing: 16

        Label {
            text: "Welcome Back"
            font.pixelSize: 28
            font.bold: true
        }

        TextField {
            id: emailField

            Layout.fillWidth: true
            placeholderText: "Email"
            inputMethodHints: Qt.ImhEmailCharactersOnly
        }

        TextField {
            id: passwordField

            Layout.fillWidth: true
            placeholderText: "Password"
            echoMode: TextInput.Password
        }

        CheckBox {
            id: keepSignedIn
            visible: Qt.platform.os === "windows"
            text: qsTr("Keep me signed in")
        }

        Label {
            Layout.fillWidth: true
            text: root.auth.errorMessage
            color: "red"
            wrapMode: Text.WordWrap
        }

        Button {
            Layout.fillWidth: true
            text: qsTr("Login")

            onClicked: {
                root.auth.login(
                    emailField.text,
                    passwordField.text,
                    keepSignedIn.checked
                )
            }
        }

        RowLayout {
            Layout.alignment: Qt.AlignHCenter

            Label {
                text: "Don't have an account?"
            }

            Button {
                text: "Register"
                flat: true

                onClicked: root.registrationRequested()
            }
        }
    }

}
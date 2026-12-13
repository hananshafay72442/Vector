import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vector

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

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            TextField {
                id: passwordField

                Layout.fillWidth: true
                placeholderText: qsTr("Password")
                echoMode: passwordFieldVisibility.checked ? TextInput.Normal : TextInput.Password
                inputMethodHints: Qt.ImhSensitiveData | Qt.ImhNoPredictiveText
                                | Qt.ImhNoAutoUppercase
            }

            RippleButton {
                id: passwordFieldVisibility

                variant: RippleButton.Quiet
                checkable: true
                text: checked ? qsTr("Hide") : qsTr("Show")
                Accessible.name: checked ? qsTr("Hide password") : qsTr("Show password")
            }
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

        RippleButton {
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

            RippleButton {
                variant: RippleButton.Quiet
                text: "Register"

                onClicked: root.registrationRequested()
            }
        }
    }

}
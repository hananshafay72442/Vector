import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Vector

Page {
    id: root

    required property var auth

    signal loginRequested()

    property string validationMessage: ""
    property bool registrationAttempted: false

    ColumnLayout {
        anchors.centerIn: parent
        width: Math.min(root.width - 48, 380)
        spacing: 14

        Label {
            text: "Create Account"
            font.pixelSize: 28
            font.bold: true
        }

        TextField {
            id: nameField

            Layout.fillWidth: true
            placeholderText: "Full Name"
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

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            TextField {
                id: confirmPasswordField

                Layout.fillWidth: true
                placeholderText: qsTr("Confirm Password")
                echoMode: confirmPasswordFieldVisibility.checked ? TextInput.Normal : TextInput.Password
                inputMethodHints: Qt.ImhSensitiveData | Qt.ImhNoPredictiveText
                                | Qt.ImhNoAutoUppercase
            }

            RippleButton {
                id: confirmPasswordFieldVisibility

                variant: RippleButton.Quiet
                checkable: true
                text: checked ? qsTr("Hide") : qsTr("Show")
                Accessible.name: checked ? qsTr("Hide password confirmation") : qsTr("Show password confirmation")
            }
        }

        Label {
            Layout.fillWidth: true

            visible: root.validationMessage !== ""
                     || (root.registrationAttempted
                         && root.auth.errorMessage !== "")

            text: root.validationMessage !== ""
                  ? root.validationMessage
                  : root.auth.errorMessage

            color: "#dc4545"
            wrapMode: Text.WordWrap
        }

        RippleButton {
            Layout.fillWidth: true
            text: qsTr("Create Account")

            onClicked: {
                root.registrationAttempted = true
                root.validationMessage = ""

                if (passwordField.text !== confirmPasswordField.text) {
                    root.validationMessage = "Passwords do not match."
                    return
                }

                root.auth.registerUser(
                    nameField.text,
                    emailField.text,
                    passwordField.text
                )
            }
        }

        RowLayout {
            Layout.alignment: Qt.AlignHCenter

            Label {
                text: "Already have an account?"
            }

            RippleButton {
                variant: RippleButton.Quiet
                text: "Login"

                onClicked: root.loginRequested()
            }
        }
    }
}
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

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

        TextField {
            id: passwordField

            Layout.fillWidth: true
            placeholderText: "Password"
            echoMode: TextInput.Password
        }

        TextField {
            id: confirmPasswordField

            Layout.fillWidth: true
            placeholderText: "Confirm Password"
            echoMode: TextInput.Password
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

        Button {
            Layout.fillWidth: true
            text: "Create Account"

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

            Button {
                text: "Login"
                flat: true

                onClicked: root.loginRequested()
            }
        }
    }
}
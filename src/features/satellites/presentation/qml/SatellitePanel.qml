import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

RowLayout {
    id: root

    required property var satelliteModel
    property string formMessage: ""
    property string searchMessage: ""
    property string editingId: ""
    property var addDraft: ({})
    property var result: ({})
    property bool hasSearched: false

    spacing: 16

    function search() {
        root.searchMessage = ""
        root.result = root.satelliteModel.findById(searchId.text)
        root.hasSearched = true
    }

    function beginEdit() {
        root.addDraft = {
            name: nameField.text,
            launchDate: dateField.text,
            orbitIndex: orbit.currentIndex,
            active: active.checked
        }

        root.editingId = root.result.catalogId
        root.formMessage = ""
        nameField.text = root.result.name
        dateField.text = root.result.launchDate
        orbit.currentIndex = orbit.find(root.result.orbitType)
        active.checked = root.result.active
        nameField.forceActiveFocus()
    }

    function finishEdit() {
        nameField.text = root.addDraft.name
        dateField.text = root.addDraft.launchDate
        orbit.currentIndex = root.addDraft.orbitIndex
        active.checked = root.addDraft.active
        root.addDraft = ({})
        root.editingId = ""
    }

    function submit() {
        if (root.editingId) {
            const id = root.editingId
            const error = root.satelliteModel.updateSatellite(
                id, nameField.text, dateField.text, orbit.currentText, active.checked
            )

            if (error) {
                root.formMessage = error
                return
            }

            if (root.result.catalogId === id)
                root.result = root.satelliteModel.findById(id)

            root.finishEdit()
            root.formMessage = qsTr("%1 updated.").arg(id)
            return
        }

        const saved = root.satelliteModel.addSatellite(
            nameField.text, dateField.text, orbit.currentText, active.checked
        )

        if (saved.catalogId) {
            root.formMessage = qsTr("%1 added.").arg(saved.catalogId)
            nameField.clear()
            dateField.clear()
        } else {
            root.formMessage = saved.error
        }
    }

    GroupBox {
        title: root.editingId ? qsTr("Edit %1").arg(root.editingId) : qsTr("Add satellite")
        Layout.fillWidth: true
        Layout.alignment: Qt.AlignTop

        GridLayout {
            anchors.fill: parent
            columns: 2

            Label { text: qsTr("Name") }
            TextField {
                id: nameField
                Layout.fillWidth: true
                placeholderText: qsTr("Satellite name")
            }

            Label { text: qsTr("Launch date") }
            TextField {
                id: dateField
                Layout.fillWidth: true
                placeholderText: "YYYY-MM-DD"
            }

            Label { text: qsTr("Orbit") }
            ComboBox {
                id: orbit
                Layout.fillWidth: true
                model: ["LEO", "MEO", "GEO"]
            }

            CheckBox {
                id: active
                Layout.columnSpan: 2
                text: qsTr("Active")
                checked: true
            }

            RowLayout {
                Layout.columnSpan: 2

                Button {
                    text: root.editingId ? qsTr("Save changes") : qsTr("Add satellite")
                    onClicked: root.submit()
                }

                Button {
                    visible: root.editingId.length > 0
                    text: qsTr("Cancel edit")
                    onClicked: {
                        root.finishEdit()
                        root.formMessage = ""
                    }
                }
            }

            Label {
                Layout.columnSpan: 2
                Layout.fillWidth: true
                visible: text.length > 0
                text: root.formMessage
                wrapMode: Text.WordWrap
            }
        }
    }

    GroupBox {
        title: qsTr("Find satellite")
        Layout.fillWidth: true
        Layout.alignment: Qt.AlignTop

        ColumnLayout {
            anchors.fill: parent

            RowLayout {
                Layout.fillWidth: true

                TextField {
                    id: searchId
                    Layout.fillWidth: true
                    placeholderText: qsTr("Enter catalog ID")
                    onTextChanged: {
                        root.hasSearched = false
                        root.searchMessage = ""
                    }
                    onAccepted: root.search()
                }

                Button {
                    text: qsTr("Search")
                    enabled: searchId.text.trim().length > 0
                    onClicked: root.search()
                }
            }

            Label {
                Layout.fillWidth: true
                visible: root.hasSearched
                wrapMode: Text.WordWrap

                text: root.result.catalogId
                    ? qsTr("%1 · %2\nLaunched %3 · %4 · %5")
                        .arg(root.result.catalogId)
                        .arg(root.result.name)
                        .arg(root.result.launchDate)
                        .arg(root.result.orbitType)
                        .arg(root.result.active ? qsTr("Active") : qsTr("Inactive"))
                    : qsTr("No satellite found with that ID.")
            }

            RowLayout {
                visible: root.hasSearched && Boolean(root.result.catalogId)
                enabled: root.editingId.length === 0

                Button {
                    text: qsTr("Edit")
                    onClicked: root.beginEdit()
                }

                Button {
                    text: qsTr("Delete")
                    onClicked: {
                        deleteDialog.catalogId = root.result.catalogId
                        deleteDialog.satelliteName = root.result.name
                        deleteDialog.open()
                    }
                }
            }

            Label {
                Layout.fillWidth: true
                visible: text.length > 0
                text: root.searchMessage
                wrapMode: Text.WordWrap
            }
        }
    }

    Dialog {
        id: deleteDialog

        property string catalogId: ""
        property string satelliteName: ""

        parent: Overlay.overlay
        anchors.centerIn: parent
        width: 360
        modal: true
        title: qsTr("Delete %1?").arg(deleteDialog.catalogId)
        standardButtons: Dialog.Ok | Dialog.Cancel

        Component.onCompleted: standardButton(Dialog.Ok).text = qsTr("Delete satellite")
        onOpened: standardButton(Dialog.Cancel).forceActiveFocus()

        contentItem: Label {
            text: qsTr("%1 will be permanently deleted.").arg(deleteDialog.satelliteName)
            wrapMode: Text.WordWrap
        }

        onAccepted: {
            const id = deleteDialog.catalogId
            const error = root.satelliteModel.deleteSatellite(id)

            if (error) {
                root.searchMessage = error
                return
            }

            root.result = ({})
            root.hasSearched = false
            searchId.clear()
            root.searchMessage = qsTr("%1 deleted.").arg(id)
        }
    }
}
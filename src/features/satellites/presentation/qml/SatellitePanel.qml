import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
    id: root

    required property var satelliteModel
    readonly property int pageSize: 5
    readonly property var records: root.satelliteModel.satellites
    readonly property int pageCount: Math.max(1, Math.ceil(records.length / pageSize))
    property int pageIndex: 0
    property string message: ""

    Layout.fillHeight: true
    spacing: 12

    onPageCountChanged: pageIndex = Math.min(pageIndex, pageCount - 1)

    function showSatellite(catalogId) {
        const index = root.records.findIndex(record => record.catalogId === catalogId)
        if (index >= 0)
            root.pageIndex = Math.floor(index / root.pageSize)
    }

    function search() {
        const record = root.satelliteModel.findById(searchId.text)
        if (record.catalogId) {
            root.showSatellite(record.catalogId)
            root.message = ""
        } else {
            root.message = qsTr("No satellite found with that ID.")
        }
    }

    RowLayout {
        Layout.fillWidth: true

        TextField {
            id: searchId
            Layout.fillWidth: true
            placeholderText: qsTr("Enter catalog ID")
            onAccepted: {
                if (text.trim().length > 0)
                    root.search()
            }
        }

        Button {
            text: qsTr("Search")
            enabled: searchId.text.trim().length > 0
            onClicked: root.search()
        }

        Button {
            text: qsTr("Add satellite")
            highlighted: true
            onClicked: editor.openFor({})
        }
    }

    Label {
        Layout.fillWidth: true
        visible: text.length > 0
        text: root.message
        wrapMode: Text.WordWrap
    }

    ListView {
        id: satelliteList

        Layout.fillWidth: true
        Layout.fillHeight: true
        Layout.preferredHeight: 300

        clip: true
        spacing: 6
        model: root.records.slice(
            root.pageIndex * root.pageSize,
            (root.pageIndex + 1) * root.pageSize
        )

        onModelChanged: positionViewAtBeginning()

        delegate: Frame {
            id: satelliteRow

            required property var modelData

            width: satelliteList.width
            padding: 8

            RowLayout {
                anchors.fill: parent

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("%1 · %2")
                            .arg(satelliteRow.modelData.catalogId)
                            .arg(satelliteRow.modelData.name)
                        font.bold: true
                        elide: Text.ElideRight
                    }

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Launched %1 · %2 · %3")
                            .arg(satelliteRow.modelData.launchDate)
                            .arg(satelliteRow.modelData.orbitType)
                            .arg(satelliteRow.modelData.active ? qsTr("Active") : qsTr("Inactive"))
                        elide: Text.ElideRight
                    }
                }

                Button {
                    text: qsTr("Edit")
                    onClicked: editor.openFor(satelliteRow.modelData)
                }

                Button {
                    text: qsTr("Delete")
                    onClicked: {
                        deleteDialog.catalogId = satelliteRow.modelData.catalogId
                        deleteDialog.satelliteName = satelliteRow.modelData.name
                        deleteDialog.open()
                    }
                }
            }
        }

        Label {
            parent: satelliteList
            anchors.centerIn: parent
            visible: satelliteList.count === 0
            text: qsTr("No satellites yet.")
        }

        ScrollBar.vertical: ScrollBar { }
    }

    RowLayout {
        Layout.alignment: Qt.AlignHCenter
        visible: root.records.length > 0

        Button {
            text: qsTr("Previous")
            enabled: root.pageIndex > 0
            onClicked: root.pageIndex -= 1
        }

        Label {
            text: qsTr("Page %1 of %2").arg(root.pageIndex + 1).arg(root.pageCount)
        }

        Button {
            text: qsTr("Next")
            enabled: root.pageIndex + 1 < root.pageCount
            onClicked: root.pageIndex += 1
        }
    }

    Dialog {
        id: editor

        property string catalogId: ""
        property string error: ""

        parent: Overlay.overlay
        anchors.centerIn: parent
        width: 380
        modal: true
        closePolicy: Popup.CloseOnEscape
        title: editor.catalogId ? qsTr("Edit %1").arg(editor.catalogId) : qsTr("Add satellite")
        onOpened: nameField.forceActiveFocus()

        function openFor(record) {
            editor.catalogId = record.catalogId || ""
            editor.error = ""
            nameField.text = record.name || ""
            dateField.text = record.launchDate || ""
            orbitBox.currentIndex = record.orbitType ? orbitBox.find(record.orbitType) : 0
            activeBox.checked = record.catalogId ? record.active : true
            editor.open()
        }

        function save() {
            let id = editor.catalogId

            if (id) {
                editor.error = root.satelliteModel.updateSatellite(
                    id, nameField.text, dateField.text, orbitBox.currentText, activeBox.checked
                )
            } else {
                const saved = root.satelliteModel.addSatellite(
                    nameField.text, dateField.text, orbitBox.currentText, activeBox.checked
                )
                id = saved.catalogId || ""
                editor.error = saved.error || ""
            }

            if (editor.error.length > 0)
                return

            root.showSatellite(id)
            root.message = editor.catalogId
                ? qsTr("%1 updated.").arg(id)
                : qsTr("%1 added.").arg(id)
            editor.close()
        }

        contentItem: ColumnLayout {
            spacing: 12

            GridLayout {
                Layout.fillWidth: true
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
                    id: orbitBox
                    Layout.fillWidth: true
                    model: ["LEO", "MEO", "GEO"]
                }

                CheckBox {
                    id: activeBox
                    Layout.columnSpan: 2
                    text: qsTr("Active")
                }
            }

            Label {
                Layout.fillWidth: true
                visible: text.length > 0
                text: editor.error
                wrapMode: Text.WordWrap
            }

            RowLayout {
                Layout.alignment: Qt.AlignRight

                Button {
                    text: qsTr("Cancel")
                    onClicked: editor.reject()
                }

                Button {
                    text: qsTr("Save")
                    highlighted: true
                    onClicked: editor.save()
                }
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
            root.message = error || qsTr("%1 deleted.").arg(id)
        }
    }
}
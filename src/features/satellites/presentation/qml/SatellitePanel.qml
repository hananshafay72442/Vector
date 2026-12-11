import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

RowLayout {
    id: root

    required property var satelliteModel
    property string addMessage: ""
    property var result: ({})
    property bool hasSearched: false

    spacing: 16

    function search() {
        root.result = root.satelliteModel.findById(searchId.text)
        root.hasSearched = true
    }

    GroupBox {
        title: qsTr("Add satellite")
        Layout.fillWidth: true
        Layout.alignment: Qt.AlignTop

        GridLayout {
            anchors.fill: parent
            columns: 2

            Label { text: qsTr("Catalog ID") }
            TextField {
                id: addId
                Layout.fillWidth: true
                placeholderText: "SAT-001"
            }

            Label { text: qsTr("Name") }
            TextField {
                id: addName
                Layout.fillWidth: true
                placeholderText: qsTr("Satellite name")
            }

            Label { text: qsTr("Launch date") }
            TextField {
                id: addDate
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

            Button {
                Layout.columnSpan: 2
                text: qsTr("Add satellite")

                onClicked: {
                    const error = root.satelliteModel.addSatellite(
                        addId.text, addName.text, addDate.text,
                        orbit.currentText, active.checked
                    )

                    if (error === "") {
                        root.addMessage = qsTr("Satellite added.")
                        addId.clear()
                        addName.clear()
                        addDate.clear()
                    } else {
                        root.addMessage = error
                    }
                }
            }

            Label {
                Layout.columnSpan: 2
                Layout.fillWidth: true
                visible: text.length > 0
                text: root.addMessage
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
                    onTextChanged: root.hasSearched = false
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
        }
    }
}
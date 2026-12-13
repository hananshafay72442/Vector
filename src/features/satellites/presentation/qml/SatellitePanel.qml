import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Templates as T
import Vector

ColumnLayout {
    id: root

    required property var satelliteModel
    required property var colors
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

    T.Frame {
        Layout.fillWidth: true
        padding: 12
        implicitHeight: implicitContentHeight + topPadding + bottomPadding

        background: Rectangle {
            radius: 10
            color: root.colors.surface
            border.color: root.colors.border
        }

        contentItem: RowLayout {
            spacing: 8

            TextField {
                id: searchId
                Layout.fillWidth: true
                Layout.minimumWidth: 105
                placeholderText: qsTr("Enter catalog ID")
                onAccepted: {
                    if (text.trim().length > 0)
                        root.search()
                }
            }

            RippleButton {
                variant: RippleButton.Secondary
                text: qsTr("Search")
                enabled: searchId.text.trim().length > 0
                onClicked: root.search()
            }

            RippleButton {
                variant: RippleButton.Secondary
                text: qsTr("Undo last edit")
                enabled: root.satelliteModel.canUndoEdit
                onClicked: {
                    const result = root.satelliteModel.undoLastEdit()
                    if (result.catalogId) {
                        root.showSatellite(result.catalogId)
                        root.message = qsTr("Last edit to %1 undone.").arg(result.catalogId)
                    } else {
                        root.message = result.error || ""
                    }
                }
            }

            RippleButton {
                text: qsTr("Add satellite")
                onClicked: editor.openFor({})
            }
        }
    }

    Label {
        Layout.fillWidth: true
        visible: text.length > 0
        text: root.message
        color: root.colors.text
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

        delegate: T.Frame {
            id: satelliteRow

            required property var modelData

            width: satelliteList.width
            implicitHeight: implicitContentHeight + topPadding + bottomPadding
            padding: 11

            background: Rectangle {
                radius: 9
                color: root.colors.surface
                border.color: root.colors.border
            }

            contentItem: RowLayout {
                spacing: 8

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 3

                    Label {
                        Layout.fillWidth: true
                        text: satelliteRow.modelData.name
                        color: root.colors.text
                        font.pixelSize: 15
                        font.weight: Font.DemiBold
                        elide: Text.ElideRight
                    }

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("%1 · %2 · Launched %3")
                            .arg(satelliteRow.modelData.catalogId)
                            .arg(satelliteRow.modelData.orbitType)
                            .arg(satelliteRow.modelData.launchDate)
                        color: root.colors.muted
                        font.pixelSize: 12
                        elide: Text.ElideRight
                    }
                }

                Label {
                    Layout.minimumWidth: implicitWidth
                    text: satelliteRow.modelData.active ? qsTr("Active") : qsTr("Inactive")
                    color: root.colors.muted
                    font.pixelSize: 13
                }

                RippleButton {
                    variant: RippleButton.Secondary
                    text: qsTr("Edit")
                    onClicked: editor.openFor(satelliteRow.modelData)
                }

                RippleButton {
                    variant: RippleButton.Danger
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
            color: root.colors.muted
        }

        ScrollBar.vertical: ScrollBar { }
    }

    RowLayout {
        Layout.alignment: Qt.AlignHCenter
        visible: root.records.length > 0

        RippleButton {
            variant: RippleButton.Secondary
            text: qsTr("Previous")
            enabled: root.pageIndex > 0
            onClicked: root.pageIndex -= 1
        }

        Label {
            text: qsTr("Page %1 of %2").arg(root.pageIndex + 1).arg(root.pageCount)
            color: root.colors.muted
        }

        RippleButton {
            variant: RippleButton.Secondary
            text: qsTr("Next")
            enabled: root.pageIndex + 1 < root.pageCount
            onClicked: root.pageIndex += 1
        }
    }

    Dialog {
        id: editor

        property string catalogId: ""
        property string error: ""
        property string launchDate: ""
        property string chargeDate: ""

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
            editor.launchDate = record.launchDate || ""
            editor.chargeDate = record.lastChargedOn || ""
            orbitBox.currentIndex = record.orbitType ? orbitBox.find(record.orbitType) : 0
            activeBox.checked = record.catalogId ? record.active : true
            editor.open()
        }

        function save() {
            let id = editor.catalogId

            if (id) {
                editor.error = root.satelliteModel.updateSatellite(
                    id, nameField.text, editor.launchDate, orbitBox.currentText,
                    activeBox.checked, editor.chargeDate
                )
            } else {
                const saved = root.satelliteModel.addSatellite(
                    nameField.text, editor.launchDate, orbitBox.currentText,
                    activeBox.checked, editor.chargeDate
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
                RippleButton {
                    Layout.fillWidth: true
                    variant: RippleButton.Secondary
                    text: editor.launchDate || qsTr("Choose date")
                    onClicked: datePicker.openFor(false)
                }

                Label { text: qsTr("Last charged") }
                RippleButton {
                    Layout.fillWidth: true
                    variant: RippleButton.Secondary
                    text: editor.chargeDate || qsTr("Choose date (optional)")
                    enabled: editor.launchDate.length > 0
                    onClicked: datePicker.openFor(true)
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

                RippleButton {
                    variant: RippleButton.Secondary
                    text: qsTr("Cancel")
                    onClicked: editor.reject()
                }

                RippleButton {
                    text: qsTr("Save")
                    onClicked: editor.save()
                }
            }
        }
    }

    Dialog {
        id: datePicker

        property bool pickingChargeDate: false
        property string today: ""
        readonly property string selectedDate:
            pickingChargeDate ? editor.chargeDate : editor.launchDate
        readonly property string minimumDate:
            pickingChargeDate ? editor.launchDate : ""
        readonly property string maximumDate:
            pickingChargeDate ? today : ""

        parent: Overlay.overlay
        anchors.centerIn: parent
        width: 360
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape
        title: pickingChargeDate ? qsTr("Choose last charge date") : qsTr("Choose launch date")

        function openFor(chargeDate) {
            datePicker.pickingChargeDate = chargeDate
            datePicker.today = Qt.formatDate(new Date(), "yyyy-MM-dd")

            let date = datePicker.selectedDate || datePicker.today
            if (datePicker.minimumDate && date < datePicker.minimumDate)
                date = datePicker.minimumDate
            if (datePicker.maximumDate && date > datePicker.maximumDate)
                date = datePicker.maximumDate

            yearBox.value = Number(date.slice(0, 4))
            monthBox.currentIndex = Number(date.slice(5, 7)) - 1
            datePicker.open()
        }

        function dateText(year, month, day) {
            return ("000" + year).slice(-4) + "-"
                + ("0" + (month + 1)).slice(-2) + "-"
                + ("0" + day).slice(-2)
        }

        function isAllowed(date) {
            return (!datePicker.minimumDate || date >= datePicker.minimumDate)
                && (!datePicker.maximumDate || date <= datePicker.maximumDate)
        }

        function choose(date) {
            if (datePicker.pickingChargeDate)
                editor.chargeDate = date
            else
                editor.launchDate = date

            datePicker.close()
        }

        contentItem: ColumnLayout {
            spacing: 8

            RowLayout {
                Layout.fillWidth: true

                ComboBox {
                    id: monthBox

                    Layout.fillWidth: true
                    Accessible.name: qsTr("Month")
                    model: [
                        qsTr("January"), qsTr("February"), qsTr("March"),
                        qsTr("April"), qsTr("May"), qsTr("June"),
                        qsTr("July"), qsTr("August"), qsTr("September"),
                        qsTr("October"), qsTr("November"), qsTr("December")
                    ]
                }

                SpinBox {
                    id: yearBox

                    Accessible.name: qsTr("Year")
                    from: 1
                    to: 9999
                    value: 2000
                    editable: true
                    textFromValue: function(value) { return String(value) }
                    valueFromText: function(text) { return Number(text) }
                }
            }

            DayOfWeekRow {
                Layout.fillWidth: true
                locale: calendarGrid.locale
                spacing: calendarGrid.spacing
            }

            MonthGrid {
                id: calendarGrid

                Layout.fillWidth: true
                Layout.preferredHeight: 234
                year: yearBox.value
                month: Math.max(0, monthBox.currentIndex)
                spacing: 4

                delegate: Button {
                    id: dayButton

                    required property var model
                    readonly property bool inMonth:
                        model.month === calendarGrid.month && model.year === calendarGrid.year
                    readonly property string dateValue:
                        datePicker.dateText(model.year, model.month, model.day)

                    text: String(model.day)
                    Accessible.name: dateValue
                    opacity: inMonth ? 1 : 0
                    enabled: inMonth && datePicker.isAllowed(dateValue)
                    highlighted: dateValue === datePicker.selectedDate
                    onClicked: datePicker.choose(dateValue)
                }
            }

            RowLayout {
                Layout.fillWidth: true

                RippleButton {
                    variant: RippleButton.Quiet
                    text: qsTr("Clear date")
                    visible: datePicker.pickingChargeDate && editor.chargeDate.length > 0
                    onClicked: datePicker.choose("")
                }

                Item {
                    Layout.fillWidth: true
                }

                RippleButton {
                    variant: RippleButton.Secondary
                    text: qsTr("Cancel")
                    onClicked: datePicker.reject()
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
        onOpened: cancelDelete.forceActiveFocus()

        footer: DialogButtonBox {
            RippleButton {
                id: cancelDelete

                variant: RippleButton.Secondary
                text: qsTr("Cancel")
                DialogButtonBox.buttonRole: DialogButtonBox.RejectRole
            }

            RippleButton {
                variant: RippleButton.Danger
                text: qsTr("Delete satellite")
                DialogButtonBox.buttonRole: DialogButtonBox.AcceptRole
            }
        }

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
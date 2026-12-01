import QtQuick
import QtQuick.Controls
import QtQml.Models

TableView {
  id: root

  columnSpacing: 1
  rowSpacing: 1
  clip: true

  boundsBehavior: Flickable.StopAtBounds
  selectionModel: ItemSelectionModel {
    id: selector
    model: root.model
  }
  selectionMode: TableView.SingleSelection
  selectionBehavior: TableView.SelectRows

  columnWidthProvider: function(column) {
    if (column == 0) { return 100; }
    if (column == 1) { return 100; }

    let width = explicitColumnWidth(column);
    if (width >= 0) {
      return width;
    }
    return implicitColumnWidth(column)
  }

  delegate: DelegateChooser {
    DelegateChoice {
      column: 0

      Text {
        required property var selected

        text: display
        color: selected ? "red" : "black"
        font.family: "monospace"
      }
    }

    DelegateChoice {
      column: 1

      Text {
        required property var selected

        text: display
        color: selected ? "red" : "black"
        font.family: "monospace"
      }
    }

    DelegateChoice {
      column: 2

      Text {
        required property var selected

        text: display
        color: selected ? "red" : "black"
        font.family: "monospace"
      }
    }
  }

  function select(index) {
    selector.select(index, ItemSelectionModel.ClearAndSelect | ItemSelectionModel.Rows);
  }

  ScrollBar.vertical: ScrollBar { policy: ScrollBar.AlwaysOn }
}

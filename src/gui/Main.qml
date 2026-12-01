import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import App

ApplicationWindow {
  width: 640
  height: 480
  visible: true
  title: "qbki-emu"

  menuBar: MenuBar {
    Menu {
      title: "File"

      MenuItem {
        text: "Open"
        onTriggered: fileDialog.open()
      }
    }


    Menu {
      title: "Tick"

      MenuItem {
        text: "Tick"
        onTriggered: cpu_model.tick();
      }
    }
  }


  CPUModel {
    id: cpuModel
  }

  InstructionsModel {
    id: instructionsModel
  }

  RowLayout {
    anchors.fill: parent

    CPU {
      id: cpuView
      Layout.fillWidth: true
      Layout.fillHeight: true
      model: cpuModel
    }

    Instructions {
      id: instructionsView
      Layout.fillWidth: true
      Layout.fillHeight: true
      model: instructionsModel
    }

    ColumnLayout {
      Button {
        text: "To MBR"
        onClicked: function () {
          const currentIp = instructionsModel.find(0x7C00);
          instructionsView.positionViewAtRow(currentIp.row, TableView.AlignVCenter);
        }
      }

      Button {
        text: "Tick"
        onClicked: () => {
          cpuView.tick();
          const currentIp = instructionsModel.find(cpuModel.ip);
          instructionsView.positionViewAtRow(currentIp.row, TableView.AlignVCenter);
          instructionsView.select(instructionsView.index(currentIp.row, 0));
        }
      }
    }
  }

  FileDialog {
    id: fileDialog
    onAccepted: () => {
      const content = FS.loadBinary(fileDialog.selectedFile);
      cpuModel.loadBinary(content);
      instructionsModel.loadBinary(content);
    }
  }
}

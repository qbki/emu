import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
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

  CPU {
    model: cpuModel
  }

  FileDialog {
    id: fileDialog
    onAccepted: () => {
      const content = FS.loadBinary(fileDialog.selectedFile);
      cpuModel.loadBinary(content);
    }
  }
}

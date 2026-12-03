import QtCore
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

      Menu {
        id: recentFilesMenu
        title: "Recent"

        Instantiator {
          model: settings.recentFiles
          delegate: MenuItem {
            text: new URL(modelData).pathname
            contentItem: Text {
                text: parent.text
                elide: Text.ElideLeft
            }
            onTriggered: () => {
              const content = FS.loadBinary(modelData);
              cpuModel.loadBinary(content);
              instructionsModel.loadBinary(content);
            }
          }
          onObjectAdded: (index, object) => recentFilesMenu.insertItem(index, object)
          onObjectRemoved: (index, object) => recentFilesMenu.removeItem(object)
        }
      }
    }
  }

  Settings {
    id: settings
    property var recentFiles: []
  }

  CPUModel {
    id: cpuModel
  }

  InstructionsModel {
    id: instructionsModel
    cpuModel: cpuModel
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

      Button {
        text: "Update Mem."
        onClicked: () => {
          instructionsModel.updateMemory();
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
      const selectedFileStr = fileDialog.selectedFile.toString();
      const filtered = [...settings.recentFiles].filter((v) => v != selectedFileStr)
      settings.recentFiles = [selectedFileStr, ...filtered];
    }
  }
}

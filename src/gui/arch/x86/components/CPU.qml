import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import App

Item {
  required property var model;

  id: root

  function tick() {
    eaxId.reset();
    ebxId.reset();
    ecxId.reset();
    edxId.reset();

    esiId.reset();
    ediId.reset();
    ebpId.reset();
    espId.reset();

    csId.reset();
    dsId.reset();
    ssId.reset();
    esId.reset();
    fsId.reset();
    gsId.reset();

    ipId.reset();

    cfId.reset();
    sfId.reset();
    zfId.reset();
    dfId.reset();
    ofId.reset();

    root.model.tick();
  }

  component Register : RowLayout {
    property string caption;
    property var value;
    property var size: 8;

    id: rootRegister
    implicitHeight: captionId.height + valueId.height

    function reset() {
      captionId.color = "black";
      valueId.color = "black";
    }

    Text {
      id: captionId
      text: rootRegister.caption
      horizontalAlignment: Text.AlignRight
      font.family: "monospace"
      font.pointSize: 14
    }

    Text {
      id: valueId
      text: rootRegister.value.toString(16).padStart(rootRegister.size, "0")
      font.family: "monospace"
      font.pointSize: 14
    }

    onValueChanged: {
      if (inner.isTouched && rootRegister.value !== inner.savedValue) {
        valueId.color = "red";
      }
      inner.isTouched = true;
      inner.savedValue = rootRegister.value;
    }

    QtObject {
      id: inner
      property bool isTouched: false;
      property var savedValue: 0;
    }
  }

  component Flag : ColumnLayout {
    property string caption;
    property string tooltip;
    property var value;

    id: rootFlag

    function reset() {
      captionId.color = "black";
      valueId.color = "black";
    }

    Text {
      id: captionId
      text: rootFlag.caption
      horizontalAlignment: Text.AlignRight
      font.family: "monospace"
      font.pointSize: 14
      ToolTip.text: rootFlag.tooltip
    }

    Text {
      id: valueId
      text: Number(rootFlag.value)
      font.family: "monospace"
      font.pointSize: 14
    }

    onValueChanged: {
      if (inner.isTouched && rootFlag.value !== inner.savedValue) {
        valueId.color = "red";
      }
      inner.isTouched = true;
      inner.savedValue = rootFlag.value;
    }

    QtObject {
      id: inner
      property bool isTouched: false;
      property var savedValue: 0;
    }
  }

  ColumnLayout {
    spacing: Theme.spacing(2)

    ColumnLayout {
      Register{
        id: eaxId
        caption: "EAX"
        value: root.model.eax
      }

      Register{
        id: ebxId
        caption: "EBX"
        value: root.model.ebx
      }

      Register{
        id: ecxId
        caption: "ECX"
        value: root.model.ecx
      }

      Register{
        id: edxId
        caption: "EDX"
        value: root.model.edx
      }
    }

    ColumnLayout {
      Register{
        id: esiId
        caption: "ESI"
        value: root.model.esi
      }

      Register{
        id: ediId
        caption: "EDI"
        value: root.model.edi
      }

      Register{
        id: ebpId
        caption: "EBP"
        value: root.model.ebp
      }

      Register{
        id: espId
        caption: "ESP"
        value: root.model.esp
      }
    }

    ColumnLayout {
      Register{
        id: csId
        caption: "CS"
        value: root.model.cs
        size: 4
      }

      Register{
        id: dsId
        caption: "DS"
        value: root.model.ds
        size: 4
      }

      Register{
        id: ssId
        caption: "SS"
        value: root.model.ss
        size: 4
      }

      Register{
        id: esId
        caption: "ES"
        value: root.model.es
        size: 4
      }

      Register{
        id: fsId
        caption: "FS"
        value: root.model.fs
        size: 4
      }

      Register{
        id: gsId
        caption: "GS"
        value: root.model.gs
        size: 4
      }
    }

    ColumnLayout {
      Register{
        id: ipId
        caption: "IP"
        value: root.model.ip
      }
    }

    RowLayout {
      Flag {
        id: cfId
        caption: "C"
        value: root.model.cf
        tooltip: "Carry Flag"
      }

      Flag {
        id: sfId
        caption: "S"
        value: root.model.sf
        tooltip: "Sign Flag"
      }

      Flag {
        id: zfId
        caption: "Z"
        value: root.model.zf
        tooltip: "Zero Flag"
      }

      Flag {
        id: dfId
        caption: "D"
        value: root.model.df
        tooltip: "Direction Flag"
      }

      Flag {
        id: ofId
        caption: "O"
        value: root.model.of
        tooltip: "Overflow Flag"
      }
    }
  }
}

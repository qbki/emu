#include <cstdint>
#include <tuple>

#include <QList>
#include <vector>

#include "InstructionsModel.h"

import arch.x86.utils.tick;
import arch.x86.cpu;

import arch.x86.instruction;

namespace gui::models {

int InstructionsModel::rowCount(const QModelIndex &) const {
  return _data.size();
}


int InstructionsModel::columnCount(const QModelIndex &) const {
  return 3;
};


QVariant InstructionsModel::data(const QModelIndex &index, int role) const {
  if (role == Qt::DisplayRole) {
    auto& value = _data.at(index.row());
    switch (index.column()) {
      case 0: {
        return "0x" + QString::number(std::get<0>(value), 16).rightJustified(8, '0');
      }
      case 1: {
        auto opcodes = std::get<1>(value);
        QString result {};
        for (auto opcode : opcodes) {
          result += QString::number(opcode, 16).rightJustified(2, '0') + ' ';
        }
        return result;
      }
      case 2: {
        auto instruction = std::get<2>(value);
        return QString("%1").arg(instruction);
      }
      default:
        break;
    }
  }

  return {};
}


QHash<int, QByteArray> InstructionsModel::roleNames() const {
  return {
    {Qt::DisplayRole, "display"},
  };
}


void InstructionsModel::loadBinary(QByteArray content) {
  beginResetModel();
  std::vector<std::uint8_t> data(content.begin(), content.end());
  arch::x86::CPU cpu {};
  cpu.ip(0);
  cpu.load_mbr(data);
  _data = arch::x86::format(cpu);
  endResetModel();
}


std::uint32_t InstructionsModel::quickSearch(std::uint32_t search_value) {

  int result = 0;
  for (auto& item : _data) {
    auto sstart = std::get<0>(item);
    auto send = sstart + std::get<1>(item).size();
    if (search_value >= sstart && search_value < send) {
      return result;
    }
    result++;
  }
  return 0;
}


QModelIndex InstructionsModel::find(int ip) {
  auto found_value = quickSearch(ip);
  return this->index(found_value, 0);
}

}

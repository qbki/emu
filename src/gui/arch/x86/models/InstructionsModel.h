#pragma once
#include <QAbstractTableModel>
#include <QByteArray>
#include <QHash>
#include <QObject>
#include <QPointer>
#include <QPointer>
#include <QVariant>
#include <QtQml>
#include <cstdint>
#include <qtmetamacros.h>
#include <vector>

#include "CPUModel.h"

namespace gui::models {

class InstructionsModel : public QAbstractTableModel {
  Q_OBJECT
  QML_ELEMENT

  Q_PROPERTY(CPUModel* cpuModel READ cpuModel WRITE setCpuModel NOTIFY cpuModelChanged)

public:
  using OutFormat = std::tuple<std::uint64_t, std::vector<std::uint8_t>, std::string>;

  [[nodiscard]] int rowCount(const QModelIndex & = QModelIndex()) const override;
  [[nodiscard]] int columnCount(const QModelIndex & = QModelIndex()) const override;
  [[nodiscard]] QVariant data(const QModelIndex &index, int role) const override;
  [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

  [[nodiscard]] CPUModel* cpuModel() const;
  void setCpuModel(CPUModel* v);

  Q_INVOKABLE void loadBinary(QByteArray content);

  Q_INVOKABLE QModelIndex find(int ip);
  Q_INVOKABLE void updateMemory();

signals:
  void cpuModelChanged();

private:
  std::uint32_t quickSearch(std::uint32_t search_value);

  std::vector<OutFormat> _data {};
  QPointer<CPUModel> _cpuModel {};
};

}

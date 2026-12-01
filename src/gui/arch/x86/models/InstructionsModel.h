#pragma once
#include <cstdint>

#include <QAbstractTableModel>
#include <QByteArray>
#include <QHash>
#include <QObject>
#include <QPointer>
#include <QVariant>
#include <QtQml>
#include <qtmetamacros.h>
#include <vector>

namespace gui::models {

class InstructionsModel : public QAbstractTableModel {
  Q_OBJECT
  QML_ELEMENT

public:
  using OutFormat = std::tuple<std::uint64_t, std::vector<std::uint8_t>, std::string>;

  [[nodiscard]] int rowCount(const QModelIndex & = QModelIndex()) const override;
  [[nodiscard]] int columnCount(const QModelIndex & = QModelIndex()) const override;
  [[nodiscard]] QVariant data(const QModelIndex &index, int role) const override;
  [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

  Q_INVOKABLE void loadBinary(QByteArray content);

  Q_INVOKABLE QModelIndex find(int ip);

private:
  std::uint32_t quickSearch(std::uint32_t search_value);

  std::vector<OutFormat> _data {};
};

}

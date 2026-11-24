#pragma once
#include <QObject>
#include <QtQmlIntegration/qqmlintegration.h>
#include <qtmetamacros.h>

namespace gui::utils {

class FS : public QObject
{
  Q_OBJECT
  QML_SINGLETON
  QML_ELEMENT

public:
  FS(QObject *parent = nullptr)
    : QObject(parent)
  {}

  Q_INVOKABLE QByteArray loadBinary(QString fileName);
};

}

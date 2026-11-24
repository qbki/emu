#include <QObject>
#include <QFile>
#include <QUrl>
#include <print>

#include "FS.h"

namespace gui::utils {

QByteArray FS::loadBinary(QString fileName) {
  QUrl url(fileName);
  QFile file(url.toLocalFile());
  if(!file.open(QIODevice::ReadOnly)) {
    std::println("Can't read a file: {}, {}",
                 fileName.toStdString(),
                 file.errorString().toStdString());
    return {};
  }
  auto content = file.readAll();
  file.close();
  return content;
}

}

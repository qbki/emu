#pragma once
#include <cstdint>

#include <QObject>
#include <QtQml>
#include <QPointer>
#include <qtmetamacros.h>

namespace arch::x86 { class CPU; }

namespace gui::models {

class CPUModel : public QObject {
  Q_OBJECT
  QML_ELEMENT

  Q_PROPERTY(std::uint32_t eax READ eax WRITE setEax NOTIFY eaxChanged)
  Q_PROPERTY(std::uint32_t ebx READ ebx WRITE setEbx NOTIFY ebxChanged)
  Q_PROPERTY(std::uint32_t ecx READ ecx WRITE setEcx NOTIFY ecxChanged)
  Q_PROPERTY(std::uint32_t edx READ edx WRITE setEdx NOTIFY edxChanged)

  Q_PROPERTY(std::uint32_t esi READ esi WRITE setEsi NOTIFY esiChanged)
  Q_PROPERTY(std::uint32_t edi READ edi WRITE setEdi NOTIFY ediChanged)
  Q_PROPERTY(std::uint32_t ebp READ ebp WRITE setEbp NOTIFY ebpChanged)
  Q_PROPERTY(std::uint32_t esp READ esp WRITE setEsp NOTIFY espChanged)

  Q_PROPERTY(std::uint16_t cs READ cs WRITE setCs NOTIFY csChanged)
  Q_PROPERTY(std::uint16_t ds READ ds WRITE setDs NOTIFY dsChanged)
  Q_PROPERTY(std::uint16_t ss READ ss WRITE setSs NOTIFY ssChanged)
  Q_PROPERTY(std::uint16_t es READ es WRITE setEs NOTIFY esChanged)
  Q_PROPERTY(std::uint16_t fs READ fs WRITE setFs NOTIFY fsChanged)
  Q_PROPERTY(std::uint16_t gs READ gs WRITE setGs NOTIFY gsChanged)

  Q_PROPERTY(std::uint32_t ip READ ip WRITE setIp NOTIFY ipChanged)

  Q_PROPERTY(bool cf READ cf WRITE setCf NOTIFY cfChanged)
  Q_PROPERTY(bool sf READ sf WRITE setSf NOTIFY sfChanged)
  Q_PROPERTY(bool zf READ zf WRITE setZf NOTIFY zfChanged)
  Q_PROPERTY(bool df READ df WRITE setDf NOTIFY dfChanged)
  Q_PROPERTY(bool of READ of WRITE setOf NOTIFY ofChanged)

public:
  CPUModel(QObject *parent = nullptr);
  CPUModel(const CPUModel&) = delete;
  CPUModel(CPUModel&&) = delete;
  CPUModel& operator=(const CPUModel&) = delete;
  CPUModel& operator=(CPUModel&&) = delete;
  ~CPUModel() override;


  [[nodiscard]] std::uint32_t eax() const;
  void setEax(std::uint32_t v);

  [[nodiscard]] std::uint32_t ebx() const;
  void setEbx(std::uint32_t v);

  [[nodiscard]] std::uint32_t ecx() const;
  void setEcx(std::uint32_t v);

  [[nodiscard]] std::uint32_t edx() const;
  void setEdx(std::uint32_t v);


  [[nodiscard]] std::uint32_t esi() const;
  void setEsi(std::uint32_t v);

  [[nodiscard]] std::uint32_t edi() const;
  void setEdi(std::uint32_t v);

  [[nodiscard]] std::uint32_t ebp() const;
  void setEbp(std::uint32_t v);

  [[nodiscard]] std::uint32_t esp() const;
  void setEsp(std::uint32_t v);


  [[nodiscard]] std::uint16_t cs() const;
  void setCs(std::uint16_t v);

  [[nodiscard]] std::uint16_t ds() const;
  void setDs(std::uint16_t v);

  [[nodiscard]] std::uint16_t ss() const;
  void setSs(std::uint16_t v);

  [[nodiscard]] std::uint16_t es() const;
  void setEs(std::uint16_t v);

  [[nodiscard]] std::uint16_t fs() const;
  void setFs(std::uint16_t v);

  [[nodiscard]] std::uint16_t gs() const;
  void setGs(std::uint16_t v);

  [[nodiscard]] std::uint32_t ip() const;
  void setIp(std::uint32_t v);


  [[nodiscard]] bool cf() const;
  void setCf(bool v);

  [[nodiscard]] bool sf() const;
  void setSf(bool v);

  [[nodiscard]] bool zf() const;
  void setZf(bool v);

  [[nodiscard]] bool df() const;
  void setDf(bool v);

  [[nodiscard]] bool of() const;
  void setOf(bool v);


  arch::x86::CPU& cpu();

  Q_INVOKABLE void tick();
  Q_INVOKABLE void loadBinary(QByteArray content);

signals:
  void eaxChanged(std::uint32_t value);
  void ebxChanged(std::uint32_t value);
  void ecxChanged(std::uint32_t value);
  void edxChanged(std::uint32_t value);

  void esiChanged(std::uint32_t value);
  void ediChanged(std::uint32_t value);
  void ebpChanged(std::uint32_t value);
  void espChanged(std::uint32_t value);

  void csChanged(std::uint16_t value);
  void dsChanged(std::uint16_t value);
  void ssChanged(std::uint16_t value);
  void esChanged(std::uint16_t value);
  void fsChanged(std::uint16_t value);
  void gsChanged(std::uint16_t value);

  void ipChanged(std::uint32_t value);

  void cfChanged(bool value);
  void sfChanged(bool value);
  void zfChanged(bool value);
  void dfChanged(bool value);
  void ofChanged(bool value);

private:
  std::unique_ptr<arch::x86::CPU> _cpu;
};

}


#include "CPUModel.h"
#include <cstdio>
#include <memory>
#include <vector>
#include <print>

import arch.x86.cpu;
import arch.x86.utils.tick;
import utils.events;

namespace gui::models {

CPUModel::CPUModel(QObject *parent)
  : QObject(parent)
  , _cpu(std::make_unique<arch::x86::CPU>())
{
  auto eax_fn = std::make_shared<std::function<void(std::uint32_t)>>(
    [this](auto value) { this->eaxChanged(value); }
  );
  _cpu->setter_eax().add(eax_fn);

  auto ebx_fn = std::make_shared<std::function<void(std::uint32_t)>>(
    [this](auto value) { this->ebxChanged(value); }
  );
  _cpu->setter_ebx().add(ebx_fn);

  auto ecx_fn = std::make_shared<std::function<void(std::uint32_t)>>(
    [this](auto value) { this->ecxChanged(value); }
  );
  _cpu->setter_ecx().add(ecx_fn);

  auto edx_fn = std::make_shared<std::function<void(std::uint32_t)>>(
    [this](auto value) { this->edxChanged(value); }
  );
  _cpu->setter_edx().add(edx_fn);

  auto esi_fn = std::make_shared<std::function<void(std::uint32_t)>>(
    [this](auto value) { this->esiChanged(value); }
  );
  _cpu->setter_esi().add(esi_fn);

  auto edi_fn = std::make_shared<std::function<void(std::uint32_t)>>(
    [this](auto value) { this->ediChanged(value); }
  );
  _cpu->setter_edi().add(edi_fn);

  auto ebp_fn = std::make_shared<std::function<void(std::uint32_t)>>(
    [this](auto value) { this->ebpChanged(value); }
  );
  _cpu->setter_ebp().add(ebp_fn);

  auto esp_fn = std::make_shared<std::function<void(std::uint32_t)>>(
    [this](auto value) { this->espChanged(value); }
  );
  _cpu->setter_esp().add(esp_fn);

  auto cs_fn = std::make_shared<std::function<void(std::uint16_t)>>(
    [this](auto value) { this->csChanged(value); }
  );
  _cpu->setter_cs().add(cs_fn);

  auto ds_fn = std::make_shared<std::function<void(std::uint16_t)>>(
    [this](auto value) { this->dsChanged(value); }
  );
  _cpu->setter_ds().add(ds_fn);

  auto ss_fn = std::make_shared<std::function<void(std::uint16_t)>>(
    [this](auto value) { this->ssChanged(value); }
  );
  _cpu->setter_ss().add(ss_fn);

  auto es_fn = std::make_shared<std::function<void(std::uint16_t)>>(
    [this](auto value) { this->esChanged(value); }
  );
  _cpu->setter_es().add(es_fn);

  auto fs_fn = std::make_shared<std::function<void(std::uint16_t)>>(
    [this](auto value) { this->fsChanged(value); }
  );
  _cpu->setter_fs().add(fs_fn);

  auto gs_fn = std::make_shared<std::function<void(std::uint16_t)>>(
    [this](auto value) { this->gsChanged(value); }
  );
  _cpu->setter_gs().add(gs_fn);

  auto ip_fn = std::make_shared<std::function<void(std::uint32_t)>>(
    [this](auto value) { this->ipChanged(value); }
  );
  _cpu->setter_ip().add(ip_fn);

  auto cf_fn = std::make_shared<std::function<void(bool)>>(
    [this](auto value) { this->cfChanged(value); }
  );
  _cpu->setter_cf().add(cf_fn);

  auto sf_fn = std::make_shared<std::function<void(bool)>>(
    [this](auto value) { this->sfChanged(value); }
  );
  _cpu->setter_sf().add(sf_fn);

  auto zf_fn = std::make_shared<std::function<void(bool)>>(
    [this](auto value) { this->zfChanged(value); }
  );
  _cpu->setter_zf().add(zf_fn);

  auto df_fn = std::make_shared<std::function<void(bool)>>(
    [this](auto value) { this->dfChanged(value); }
  );
  _cpu->setter_df().add(df_fn);

  auto of_fn = std::make_shared<std::function<void(bool)>>(
    [this](auto value) { this->ofChanged(value); }
  );
  _cpu->setter_of().add(of_fn);
}


CPUModel::~CPUModel() {
}


std::uint32_t
CPUModel::eax() const {
  return _cpu->eax();
}


void
CPUModel::setEax(std::uint32_t value) {
  if (value == _cpu->eax()) return;
  _cpu->eax(value);
  eaxChanged(_cpu->eax());
}


std::uint32_t
CPUModel::ebx() const {
  return _cpu->ebx();
}


void
CPUModel::setEbx(std::uint32_t value) {
  if (value == _cpu->ebx()) return;
  _cpu->ebx(value);
  ebxChanged(_cpu->ebx());
}


std::uint32_t
CPUModel::ecx() const {
  return _cpu->ecx();
}


void
CPUModel::setEcx(std::uint32_t value) {
  if (value == _cpu->ecx()) return;
  _cpu->ecx(value);
  ecxChanged(_cpu->ecx());
}


std::uint32_t
CPUModel::edx() const {
  return _cpu->edx();
}


void
CPUModel::setEdx(std::uint32_t value) {
  if (value == _cpu->edx()) return;
  _cpu->edx(value);
  edxChanged(_cpu->edx());
}


std::uint32_t
CPUModel::esi() const {
  return _cpu->esi();
}


void
CPUModel::setEsi(std::uint32_t value) {
  if (value == _cpu->esi()) return;
  _cpu->esi(value);
  esiChanged(_cpu->esi());
}


std::uint32_t
CPUModel::edi() const {
  return _cpu->edi();
}


void
CPUModel::setEdi(std::uint32_t value) {
  if (value == _cpu->edi()) return;
  _cpu->edi(value);
  ediChanged(_cpu->edi());
}


std::uint32_t
CPUModel::ebp() const {
  return _cpu->ebp();
}


void
CPUModel::setEbp(std::uint32_t value) {
  if (value == _cpu->ebp()) return;
  _cpu->ebp(value);
  ebpChanged(_cpu->ebp());
}


std::uint32_t
CPUModel::esp() const {
  return _cpu->esp();
}


void
CPUModel::setEsp(std::uint32_t value) {
  if (value == _cpu->esp()) return;
  _cpu->esp(value);
  espChanged(_cpu->esp());
}


std::uint16_t
CPUModel::cs() const {
  return _cpu->cs();
}


void
CPUModel::setCs(std::uint16_t value) {
  if (value == _cpu->cs()) return;
  _cpu->cs(value);
  csChanged(_cpu->cs());
}


std::uint16_t
CPUModel::ds() const {
  return _cpu->ds();
}


void
CPUModel::setDs(std::uint16_t value) {
  if (value == _cpu->ds()) return;
  _cpu->ds(value);
  dsChanged(_cpu->ds());
}


std::uint16_t
CPUModel::ss() const {
  return _cpu->ss();
}


void
CPUModel::setSs(std::uint16_t value) {
  if (value == _cpu->ss()) return;
  _cpu->ss(value);
  ssChanged(_cpu->ss());
}


std::uint16_t
CPUModel::es() const {
  return _cpu->es();
}


void
CPUModel::setEs(std::uint16_t value) {
  if (value == _cpu->es()) return;
  _cpu->es(value);
  ssChanged(_cpu->es());
}


std::uint16_t
CPUModel::fs() const {
  return _cpu->fs();
}


void
CPUModel::setFs(std::uint16_t value) {
  if (value == _cpu->fs()) return;
  _cpu->fs(value);
  fsChanged(_cpu->fs());
}


std::uint16_t
CPUModel::gs() const {
  return _cpu->gs();
}


void
CPUModel::setGs(std::uint16_t value) {
  if (value == _cpu->gs()) return;
  _cpu->gs(value);
  gsChanged(_cpu->gs());
}


std::uint32_t
CPUModel::ip() const {
  return _cpu->ip();
}


void
CPUModel::setIp(std::uint32_t value) {
  if (value == _cpu->ip()) return;
  _cpu->ip(value);
  ipChanged(_cpu->ip());
}


bool
CPUModel::cf() const {
  return _cpu->cf();
}


void
CPUModel::setCf(bool value) {
  if (value == _cpu->cf()) return;
  _cpu->cf(value);
  cfChanged(_cpu->cf());
}


bool
CPUModel::sf() const {
  return _cpu->sf();
}


void
CPUModel::setSf(bool value) {
  if (value == _cpu->sf()) return;
  _cpu->sf(value);
  sfChanged(_cpu->sf());
}


bool
CPUModel::zf() const {
  return _cpu->zf();
}


void
CPUModel::setZf(bool value) {
  if (value == _cpu->zf()) return;
  _cpu->zf(value);
  zfChanged(_cpu->zf());
}


bool
CPUModel::df() const {
  return _cpu->df();
}


void
CPUModel::setDf(bool value) {
  if (value == _cpu->df()) return;
  _cpu->df(value);
  dfChanged(_cpu->df());
}


bool
CPUModel::of() const {
  return _cpu->of();
}


void
CPUModel::setOf(bool value) {
  if (value == _cpu->of()) return;
  _cpu->of(value);
  ofChanged(_cpu->of());
}


arch::x86::CPU& CPUModel::cpu() {
  return *_cpu;
}


void
CPUModel::tick() {
  arch::x86::tick(*_cpu);
}


void
CPUModel::loadBinary(QByteArray content)
{
  std::vector<std::uint8_t> data(content.begin(), content.end());
  _cpu->load_com(data);
  _cpu->drive(data);
}

}

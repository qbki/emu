module;
#include <algorithm>
#include <cstdint>
#include <format>
#include <vector>
#include <cmath>
export module arch.x86.cpu;

import utils.setter;
import utils.flow;

namespace arch::x86 {

export
class CPU {
public:
  static const std::size_t MBR_START {0x7C00};
  static const std::size_t COM_START {0x0100};

  CPU() {
    _memory.resize(1024 * 1024);
    _esp.set(0xfffe);
    _ip.set(COM_START);
  }

  [[nodiscard]] std::uint32_t eax() const { return _eax.get(); }
  void eax(std::uint32_t value) { _eax.set(value); }

  [[nodiscard]] std::uint16_t ax() const { return get_xs(_eax); }
  void ax(std::uint16_t value) { set_xs(_eax, value); }

  [[nodiscard]] std::uint8_t ah() const { return get_hs(_eax); }
  void ah(std::uint8_t value) { set_hs(_eax, value); }

  [[nodiscard]] std::uint8_t al() const { return get_ls(_eax); }
  void al(std::uint8_t value) { set_ls(_eax, value); }


  [[nodiscard]] std::uint32_t ecx() const { return _ecx.get(); }
  void ecx(std::uint32_t value) { _ecx.set(value); }

  [[nodiscard]] std::uint16_t cx() const { return get_xs(_ecx); }
  void cx(std::uint16_t value) { set_xs(_ecx, value); }

  [[nodiscard]] std::uint8_t ch() const { return get_hs(_ecx); }
  void ch(std::uint8_t value) { set_hs(_ecx, value); }

  [[nodiscard]] std::uint8_t cl() const { return get_ls(_ecx); }
  void cl(std::uint8_t value) { set_ls(_ecx, value); }


  [[nodiscard]] std::uint32_t edx() const { return _edx.get(); }
  void edx(std::uint32_t value) { _edx.set(value); }

  [[nodiscard]] std::uint16_t dx() const { return get_xs(_edx); }
  void dx(std::uint16_t value) { set_xs(_edx, value); }

  [[nodiscard]] std::uint8_t dh() const { return get_hs(_edx); }
  void dh(std::uint8_t value) { set_hs(_edx, value); }

  [[nodiscard]] std::uint8_t dl() const { return get_ls(_edx); }
  void dl(std::uint8_t value) { set_ls(_edx, value); }


  [[nodiscard]] std::uint32_t ebx() const { return _ebx.get(); }
  void ebx(std::uint32_t value) { _ebx.set(value); }

  [[nodiscard]] std::uint16_t bx() const { return get_xs(_ebx); }
  void bx(std::uint16_t value) { set_xs(_ebx, value); }

  [[nodiscard]] std::uint8_t bh() const { return get_hs(_ebx); }
  void bh(std::uint8_t value) { set_hs(_ebx, value); }

  [[nodiscard]] std::uint8_t bl() const { return get_ls(_ebx); }
  void bl(std::uint8_t value) { set_ls(_ebx, value); }


  [[nodiscard]] std::uint32_t esp() const { return _esp.get(); }
  void esp(std::uint32_t value) { _esp.set(value); }

  [[nodiscard]] std::uint16_t sp() const { return static_cast<std::uint16_t>(_esp.get()); }
  void sp(std::uint16_t value) { _esp.set(value); }


  [[nodiscard]] std::uint32_t ebp() const { return _ebp.get(); }
  void ebp(std::uint32_t value) { _ebp.set(value); }

  [[nodiscard]] std::uint16_t bp() const { return static_cast<std::uint16_t>(_ebp.get()); }
  void bp(std::uint16_t value) { _ebp.set(value); }


  [[nodiscard]] std::uint32_t esi() const { return _esi.get(); }
  void esi(std::uint32_t value) { _esi.set(value); }

  [[nodiscard]] std::uint16_t si() const { return static_cast<std::uint16_t>(_esi.get()); }
  void si(std::uint16_t value) { _esi.set(value); }


  [[nodiscard]] std::uint32_t edi() const { return _edi.get(); }
  void edi(std::uint32_t value) { _edi.set(value); }

  [[nodiscard]] std::uint16_t di() const { return static_cast<std::uint16_t>(_edi.get()); }
  void di(std::uint16_t value) { _edi.set(value); }

  [[nodiscard]] std::uint16_t cs() const { return _edi.get(); }
  void cs(std::uint16_t value) { _edi.set(value); }

  [[nodiscard]] std::uint16_t ds() const { return _edi.get(); }
  void ds(std::uint16_t value) { _edi.set(value); }

  [[nodiscard]] std::uint16_t ss() const { return _edi.get(); }
  void ss(std::uint16_t value) { _edi.set(value); }

  [[nodiscard]] std::uint16_t es() const { return _edi.get(); }
  void es(std::uint16_t value) { _edi.set(value); }

  [[nodiscard]] std::uint16_t fs() const { return _edi.get(); }
  void fs(std::uint16_t value) { _edi.set(value); }

  [[nodiscard]] std::uint16_t gs() const { return _edi.get(); }
  void gs(std::uint16_t value) { _edi.set(value); }


  [[nodiscard]] bool df() const { return _df.get(); }
  void df(bool value) { _df.set(value); }

  [[nodiscard]] bool zf() const { return _zf.get(); }
  void zf(bool value) { _zf.set(value); }

  [[nodiscard]] bool sf() const { return _sf.get(); }
  void sf(bool value) { _sf.set(value); }

  [[nodiscard]] bool cf() const { return _cf.get(); }
  void cf(bool value) { _cf.set(value); }

  [[nodiscard]] bool of() const { return _of.get(); }
  void of(bool value) { _of.set(value); }


  [[nodiscard]] std::uint32_t ip() const { return _ip.get(); };
  void ip(std::uint32_t value) { _ip.set(value); };
  void inc_ip() { _ip.set(_ip.get() + 1); }


  [[nodiscard]] std::uint8_t get_mem_byte() const { return _memory.at(_ip.get()); }
  [[nodiscard]] std::uint16_t get_mem_word() const {
    auto lo = _memory.at(_ip.get());
    auto hi = _memory.at(_ip.get() + 1);
    return (hi << 8) | lo;
  }


  std::uint16_t pop_stack_16() {
    _esp.set(_esp.get() + 2);
    auto a = _memory.at(_esp.get() + 0);
    auto b = _memory.at(_esp.get() + 1);
    return  (a << 8) | b;
  }

  void push_stack_16(std::uint16_t value) {
    _memory.at(_esp.get() + 0) = value >> 8;
    _memory.at(_esp.get() + 1) = value & 0xff;
    _esp.set(_esp.get() - 2);
  }


  std::vector<std::uint8_t>& memory() { return _memory; }
  void memory(const std::vector<std::uint8_t>& value) { _memory = value; }


  std::vector<std::uint8_t>& drive() { return _drive; }
  void drive(const std::vector<std::uint8_t>& value) { _drive = value; }


  void load_com(const std::vector<std::uint8_t>& data) {
    auto end = std::min(data.size(), _memory.size() - COM_START);
    std::copy(data.begin(), data.begin() + end, _memory.begin() + COM_START);
  }


  void load_mbr(const std::vector<std::uint8_t>& data) {
    const unsigned long base_mbr_size = 512ul;
    auto end = std::min(data.size(), base_mbr_size);
    std::copy(data.begin(), data.begin() + end, _memory.begin() + MBR_START);
  }


  [[nodiscard]] std::uint8_t peek(uint32_t address) const { return _memory.at(address); }

  [[nodiscard]] std::uint16_t peek_16(uint32_t address) const {
    auto a = _memory.at(address + 1);
    auto b = _memory.at(address);
    return (static_cast<std::uint8_t>(a) << 8) | b;
  }


  [[nodiscard]] std::uint8_t get_reg_value_8(std::uint8_t rm) const {
    switch (rm) {
      case 0b000: return al();
      case 0b001: return cl();
      case 0b010: return dl();
      case 0b011: return bl();
      case 0b100: return ah();
      case 0b101: return ch();
      case 0b110: return dh();
      case 0b111: return bh();
      default: utils::die("Unexpected register"); break;
    }
  }


  void set_reg_value_8(std::uint8_t rm, std::uint8_t value) {
    switch (rm) {
      case 0b000: al(value); break;
      case 0b001: cl(value); break;
      case 0b010: dl(value); break;
      case 0b011: bl(value); break;
      case 0b100: ah(value); break;
      case 0b101: ch(value); break;
      case 0b110: dh(value); break;
      case 0b111: bh(value); break;
      default: utils::die("Unexpected register"); break;
    }
  }


  [[nodiscard]] std::uint16_t get_reg_value_16(std::uint8_t rm) const {
    switch (rm) {
      case 0b000: return ax();
      case 0b001: return cx();
      case 0b010: return dx();
      case 0b011: return bx();
      case 0b100: return sp();
      case 0b101: return bp();
      case 0b110: return si();
      case 0b111: return di();
      default: utils::die("Unexpected register"); break;
    }
  }


  void set_reg_value_16(std::uint8_t rm, std::uint16_t value) {
    switch (rm) {
      case 0b000: ax(value); break;
      case 0b001: cx(value); break;
      case 0b010: dx(value); break;
      case 0b011: bx(value); break;
      case 0b100: sp(value); break;
      case 0b101: bp(value); break;
      case 0b110: si(value); break;
      case 0b111: di(value); break;
      default: utils::die("Unexpected register"); break;
    }
  }


  [[nodiscard]] std::uint16_t get_sreg_value(std::uint8_t rm) const {
    switch (rm) {
      case 0b000: return es();
      case 0b001: return cs();
      case 0b010: return ss();
      case 0b011: return ds();
      case 0b100: return fs();
      case 0b101: return gs();
      default: utils::die("Unexpected register"); break;
    }
  }


  void set_sreg_value(std::uint8_t rm, std::uint16_t value) {
    switch (rm) {
      case 0b000: es(value); break;
      case 0b001: cs(value); break;
      case 0b010: ss(value); break;
      case 0b011: ds(value); break;
      case 0b100: fs(value); break;
      case 0b101: gs(value); break;
      default: utils::die("Unexpected register"); break;
    }
  }

  std::uint8_t get_mem_value(std::uint8_t rm, int disp = 0) {
    switch (rm) {
      case 0b000: return peek(bx() + si() + disp);
      case 0b001: return peek(bx() + di() + disp);
      case 0b010: return peek(bp() + si() + disp);
      case 0b011: return peek(bp() + di() + disp);
      case 0b100: return peek(si() + disp);
      case 0b101: return peek(di() + disp);
      case 0b110: return peek(bp() + disp);
      case 0b111: return peek(bx() + disp);
      default: utils::die("Unexpected memory access"); break;
    }
  }


  std::uint8_t get_mem_value_16(std::uint8_t rm, int disp = 0) {
    switch (rm) {
      case 0b000: return peek_16(bx() + si() + disp);
      case 0b001: return peek_16(bx() + di() + disp);
      case 0b010: return peek_16(bp() + si() + disp);
      case 0b011: return peek_16(bp() + di() + disp);
      case 0b100: return peek_16(si() + disp);
      case 0b101: return peek_16(di() + disp);
      case 0b110: return peek_16(bp() + disp);
      case 0b111: return peek_16(bx() + disp);
      default: utils::die("Unexpected memory access"); break;
    }
  }


  static std::string format_rm_8(std::uint8_t rm) {
    switch (rm) {
      case 0b000: return "al";
      case 0b001: return "cl";
      case 0b010: return "dl";
      case 0b011: return "bl";
      case 0b100: return "ah";
      case 0b101: return "ch";
      case 0b110: return "dh";
      case 0b111: return "bh";
      default: utils::die("Unexpected register"); break;
    }
  }


  static std::string format_rm_16(std::uint8_t rm) {
    switch (rm) {
      case 0b000: return "ax";
      case 0b001: return "cx";
      case 0b010: return "dx";
      case 0b011: return "bx";
      case 0b100: return "sp";
      case 0b101: return "bp";
      case 0b110: return "si";
      case 0b111: return "di";
      default: utils::die("Unexpected register"); break;
    }
  }


  static std::string format_sreg(std::uint8_t rm) {
    switch (rm) {
      case 0b000: return "es";
      case 0b001: return "cs";
      case 0b010: return "ss";
      case 0b011: return "ds";
      case 0b100: return "fs";
      case 0b101: return "gs";
      case 0b110: return "??";
      case 0b111: return "??";
      default: utils::die("Unexpected register"); break;
    }
  }


  static std::string format_mem_00(std::uint8_t rm) {
    switch (rm) {
      case 0b000: return "[bx+si]";
      case 0b001: return "[bx+di]";
      case 0b010: return "[bp+si]";
      case 0b011: return "[bp+di]";
      case 0b100: return "[si]";
      case 0b101: return "[di]";
      case 0b110: return "[bp]";
      case 0b111: return "[bx]";
      default: utils::die("Unexpected memory access"); break;
    }
  }


  static std::string format_mem_01(std::uint8_t rm, std::uint8_t disp) {
    switch (rm) {
      case 0b000: return std::format("[bx+si+{:#04x}]", disp);
      case 0b001: return std::format("[bx+di+{:#04x}]", disp);
      case 0b010: return std::format("[bp+si+{:#04x}]", disp);
      case 0b011: return std::format("[bp+di+{:#04x}]", disp);
      case 0b100: return std::format("[si+{:#04x}]", disp);
      case 0b101: return std::format("[di+{:#04x}]", disp);
      case 0b110: return std::format("[bp+{:#04x}]", disp);
      case 0b111: return std::format("[bx+{:#04x}]", disp);
      default: utils::die("Unexpected memory access"); break;
    }
  }


  static std::string format_mem_10(std::uint8_t rm, std::uint16_t disp) {
    switch (rm) {
      case 0b000: return std::format("[bx+si+{:#06x}]", disp);
      case 0b001: return std::format("[bx+di+{:#06x}]", disp);
      case 0b010: return std::format("[bp+si+{:#06x}]", disp);
      case 0b011: return std::format("[bp+di+{:#06x}]", disp);
      case 0b100: return std::format("[si+{:#06x}]", disp);
      case 0b101: return std::format("[di+{:#06x}]", disp);
      case 0b110: return std::format("[bp+{:#06x}]", disp);
      case 0b111: return std::format("[bx+{:#06x}]", disp);
      default: utils::die("Unexpected memory access"); break;
    }
  }


  utils::Setter<std::uint32_t>& setter_eax() { return _eax; };
  utils::Setter<std::uint32_t>& setter_ebx() { return _ebx; };
  utils::Setter<std::uint32_t>& setter_ecx() { return _ecx; };
  utils::Setter<std::uint32_t>& setter_edx() { return _edx; };

  utils::Setter<std::uint32_t>& setter_esi() { return _esi; };
  utils::Setter<std::uint32_t>& setter_edi() { return _edi; };
  utils::Setter<std::uint32_t>& setter_ebp() { return _ebp; };
  utils::Setter<std::uint32_t>& setter_esp() { return _esp; };

  utils::Setter<std::uint16_t>& setter_cs() { return _cs; };
  utils::Setter<std::uint16_t>& setter_ds() { return _ds; };
  utils::Setter<std::uint16_t>& setter_ss() { return _ss; };
  utils::Setter<std::uint16_t>& setter_es() { return _es; };
  utils::Setter<std::uint16_t>& setter_fs() { return _fs; };
  utils::Setter<std::uint16_t>& setter_gs() { return _gs; };

  utils::Setter<std::uint32_t>& setter_ip() { return _ip; };

  utils::Setter<bool>& setter_cf() { return _cf; };
  utils::Setter<bool>& setter_sf() { return _sf; };
  utils::Setter<bool>& setter_zf() { return _zf; };
  utils::Setter<bool>& setter_df() { return _df; };
  utils::Setter<bool>& setter_of() { return _of; };

  std::vector<std::uint8_t> get_opcodes(std::uint32_t start_address, int size) {
    return {_memory.begin() + start_address, _memory.begin() + start_address + size};
  }

private:
  static std::uint16_t get_xs(const utils::Setter<std::uint32_t>& setter) {
    return static_cast<std::uint16_t>(setter.get());
  }

  static void set_xs(utils::Setter<std::uint32_t>& setter, std::uint16_t value) {
    setter.set((setter.get() & 0xffff0000) | value);
  }

  static std::uint8_t get_hs(const utils::Setter<std::uint32_t>& setter) {
    return static_cast<std::uint8_t>(setter.get() >> 8);
  }

  static void set_hs(utils::Setter<std::uint32_t>& setter, std::uint8_t value) {
    setter.set((setter.get() & 0xffff00ff) | (value << 8));
  }

  static std::uint8_t get_ls(const utils::Setter<std::uint32_t>& setter) {
    return static_cast<std::uint8_t>(setter.get());;
  }

  static void set_ls(utils::Setter<std::uint32_t>& setter, std::uint8_t value) {
    setter.set((setter.get() & 0xffffff00) | value);
  }

  utils::Setter<std::uint32_t> _eax;
  utils::Setter<std::uint32_t> _ebx;
  utils::Setter<std::uint32_t> _ecx;
  utils::Setter<std::uint32_t> _edx;

  utils::Setter<std::uint32_t> _esi;
  utils::Setter<std::uint32_t> _edi;
  utils::Setter<std::uint32_t> _ebp;
  utils::Setter<std::uint32_t> _esp;

  utils::Setter<std::uint16_t> _cs;
  utils::Setter<std::uint16_t> _ds;
  utils::Setter<std::uint16_t> _ss;
  utils::Setter<std::uint16_t> _es;
  utils::Setter<std::uint16_t> _fs;
  utils::Setter<std::uint16_t> _gs;

  utils::Setter<std::uint32_t> _ip;
  utils::Setter<std::uint32_t> _flags;

  utils::Setter<bool> _df;
  utils::Setter<bool> _zf;
  utils::Setter<bool> _sf;
  utils::Setter<bool> _cf;
  utils::Setter<bool> _of;

  std::vector<std::uint8_t> _memory {};
  std::vector<std::uint8_t> _drive {};
};

}

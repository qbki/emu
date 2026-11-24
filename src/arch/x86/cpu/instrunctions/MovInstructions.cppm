module;
#include <cstdint>
#include <format>
#include <tuple>
export module arch.x86.mov_instructions;

import arch.x86.cpu;
import arch.x86.instruction;
import utils.cpu;
import utils.flow;

namespace arch::x86 {

/**
 * Opcode: 8a
 * Instruction: MOV r8 r/m8
 */
export
class Mov8aInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // ModR/M

    auto modrm = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode or displacement

    std::uint8_t mod, rm_a, rm_b;
    std::tie(mod, rm_a, rm_b) = utils::get_modrm(modrm);

    switch (mod) {
      case 0b00: {
        auto value_b = cpu.get_mem_value(rm_b);
        cpu.set_reg_value_8(rm_a, value_b);
        break;
      }
      case 0b01: {
        auto disp = cpu.get_mem_byte();
        cpu.inc_ip();
        auto value_b = cpu.get_mem_value(rm_b, disp);
        cpu.set_reg_value_8(rm_a, value_b);
        break;
      }
      case 0b10: {
        auto disp = cpu.get_mem_word();
        cpu.inc_ip();
        cpu.inc_ip();
        auto value_b = cpu.get_mem_value(rm_b, disp);
        cpu.set_reg_value_8(rm_a, value_b);
        break;
      }
      case 0b11: {
        auto value_b = cpu.get_reg_value_8(rm_b);
        cpu.set_reg_value_8(rm_a, value_b);
        break;
      }
      default:
        utils::die("Unexpected mode");
        break;
    }
  }

  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();

    cpu.inc_ip(); // ModR/M

    auto modrm = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode or displacement

    std::uint8_t mod, rm_a, rm_b;
    std::tie(mod, rm_a, rm_b) = utils::get_modrm(modrm);

    switch (mod) {
      case 0b00: {
        return {start_address,
                3,
                std::format("mov {}, {}", CPU::format_rm_8(rm_a), CPU::format_mem_00(rm_b))};
        break;
      }
      case 0b01: {
        auto disp = cpu.get_mem_byte();
        cpu.inc_ip();
        return {start_address,
                4,
                std::format("mov {}, {}", CPU::format_rm_8(rm_a), CPU::format_mem_01(rm_b, disp))};
        break;
      }
      case 0b10: {
        auto disp = cpu.get_mem_word();
        cpu.inc_ip();
        cpu.inc_ip();
        return {start_address,
                5,
                std::format("mov {}, {}", CPU::format_rm_8(rm_a), CPU::format_mem_10(rm_b, disp))};
        break;
      }
      case 0b11: {
        return {start_address,
                3,
                std::format("mov {}, {}", CPU::format_rm_8(rm_a), CPU::format_rm_8(rm_b))};
        break;
      }
      default:
        utils::die("Unexpected mode");
        break;
    }
  }
};


/**
 * Opcode: 8e
 * Instruction: MOV Sreg r/m16
 */
export
class Mov8eInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // ModR/M

    auto modrm = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode or displacement

    std::uint8_t mod, rm_a, rm_b;
    std::tie(mod, rm_a, rm_b) = utils::get_modrm(modrm);

    switch (mod) {
      case 0b00: {
        auto value_b = cpu.get_mem_value(rm_b);
        cpu.set_sreg_value(rm_a, value_b);
        break;
      }
      case 0b01: {
        auto disp = cpu.get_mem_byte();
        cpu.inc_ip();
        auto value_b = cpu.get_mem_value(rm_b, disp);
        cpu.set_sreg_value(rm_a, value_b);
        break;
      }
      case 0b10: {
        auto disp = cpu.get_mem_word();
        cpu.inc_ip();
        cpu.inc_ip();
        auto value_b = cpu.get_mem_value(rm_b, disp);
        cpu.set_sreg_value(rm_a, value_b);
        break;
      }
      case 0b11: {
        auto value_b = cpu.get_reg_value_8(rm_b);
        cpu.set_sreg_value(rm_a, value_b);
        break;
      }
      default:
        utils::die("Unexpected mode");
        break;
    }
  }

  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();

    cpu.inc_ip(); // ModR/M

    auto modrm = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode or displacement

    std::uint8_t mod, rm_a, rm_b;
    std::tie(mod, rm_a, rm_b) = utils::get_modrm(modrm);

    switch (mod) {
      case 0b00: {
        return {start_address,
                3,
                std::format("mov {}, {}", CPU::format_sreg(rm_a), CPU::format_mem_00(rm_b))};
        break;
      }
      case 0b01: {
        auto disp = cpu.get_mem_byte();
        cpu.inc_ip();
        return {start_address,
                4,
                std::format("mov {}, {}", CPU::format_sreg(rm_a), CPU::format_mem_01(rm_b, disp))};
        break;
      }
      case 0b10: {
        auto disp = cpu.get_mem_word();
        cpu.inc_ip();
        cpu.inc_ip();
        return {start_address,
                5,
                std::format("mov {}, {}", CPU::format_sreg(rm_a), CPU::format_mem_10(rm_b, disp))};
        break;
      }
      case 0b11: {
        return {start_address,
                3,
                std::format("mov {}, {}", CPU::format_sreg(rm_a), CPU::format_rm_16(rm_b))};
        break;
      }
      default:
        utils::die("Unexpected mode");
        break;
    }
  }
};


/**
 * Opcode: 80+r
 * Instruction: MOV r8 imm8
 */
export
class Mov80Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // ModR/M

    auto opcode = cpu.get_mem_byte();
    auto rm = opcode & 0b111;

    cpu.inc_ip(); // Immediate 8-bit value

    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    cpu.set_reg_value_8(rm, value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();

    cpu.inc_ip(); // ModR/M

    auto opcode = cpu.get_mem_byte();
    auto rm = opcode & 0b111;

    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();

    cpu.inc_ip(); // Next opcode

    return {start_address,
            3,
            std::format("mov {}, {:#04x}", CPU::format_rm_8(rm), value)};
  };
};


}

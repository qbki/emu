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
                cpu.get_opcodes(start_address, 3),
                std::format("mov {}, {}", CPU::format_rm_8(rm_a), CPU::format_mem_00(rm_b))};
        break;
      }
      case 0b01: {
        auto disp = cpu.get_mem_byte();
        cpu.inc_ip();
        return {start_address,
                cpu.get_opcodes(start_address, 4),
                std::format("mov {}, {}", CPU::format_rm_8(rm_a), CPU::format_mem_01(rm_b, disp))};
        break;
      }
      case 0b10: {
        auto disp = cpu.get_mem_word();
        cpu.inc_ip();
        cpu.inc_ip();
        return {start_address,
                cpu.get_opcodes(start_address, 5),
                std::format("mov {}, {}", CPU::format_rm_8(rm_a), CPU::format_mem_10(rm_b, disp))};
        break;
      }
      case 0b11: {
        return {start_address,
                cpu.get_opcodes(start_address, 3),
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
 * Opcode: 8b
 * Instruction: MOV r16/32 r/m16/32
 */
export
class Mov8bInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // ModR/M

    auto modrm = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode or displacement

    std::uint8_t mod, rm_a, rm_b;
    std::tie(mod, rm_a, rm_b) = utils::get_modrm(modrm);

    switch (mod) {
      case 0b00: {
        auto value_b = cpu.get_mem_value_16(rm_b);
        cpu.set_reg_value_16(rm_a, value_b);
        break;
      }
      case 0b01: {
        auto disp = cpu.get_mem_byte();
        cpu.inc_ip();
        auto value_b = cpu.get_mem_value_16(rm_b, disp);
        cpu.set_reg_value_16(rm_a, value_b);
        break;
      }
      case 0b10: {
        auto disp = cpu.get_mem_word();
        cpu.inc_ip();
        cpu.inc_ip();
        auto value_b = cpu.get_mem_value_16(rm_b, disp);
        cpu.set_reg_value_16(rm_a, value_b);
        break;
      }
      case 0b11: {
        auto value_b = cpu.get_reg_value_16(rm_b);
        cpu.set_reg_value_16(rm_a, value_b);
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
                cpu.get_opcodes(start_address, 3),
                std::format("mov {}, {}", CPU::format_rm_16(rm_a), CPU::format_mem_00(rm_b))};
        break;
      }
      case 0b01: {
        auto disp = cpu.get_mem_byte();
        cpu.inc_ip();
        return {start_address,
                cpu.get_opcodes(start_address, 4),
                std::format("mov {}, {}", CPU::format_rm_16(rm_a), CPU::format_mem_01(rm_b, disp))};
        break;
      }
      case 0b10: {
        auto disp = cpu.get_mem_word();
        cpu.inc_ip();
        cpu.inc_ip();
        return {start_address,
                cpu.get_opcodes(start_address, 5),
                std::format("mov {}, {}", CPU::format_rm_16(rm_a), CPU::format_mem_10(rm_b, disp))};
        break;
      }
      case 0b11: {
        return {start_address,
                cpu.get_opcodes(start_address, 3),
                std::format("mov {}, {}", CPU::format_rm_16(rm_a), CPU::format_rm_8(rm_b))};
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
                cpu.get_opcodes(start_address, 3),
                std::format("mov {}, {}", CPU::format_sreg(rm_a), CPU::format_mem_00(rm_b))};
        break;
      }
      case 0b01: {
        auto disp = cpu.get_mem_byte();
        cpu.inc_ip();
        return {start_address,
                cpu.get_opcodes(start_address, 4),
                std::format("mov {}, {}", CPU::format_sreg(rm_a), CPU::format_mem_01(rm_b, disp))};
        break;
      }
      case 0b10: {
        auto disp = cpu.get_mem_word();
        cpu.inc_ip();
        cpu.inc_ip();
        return {start_address,
                cpu.get_opcodes(start_address, 5),
                std::format("mov {}, {}", CPU::format_sreg(rm_a), CPU::format_mem_10(rm_b, disp))};
        break;
      }
      case 0b11: {
        return {start_address,
                cpu.get_opcodes(start_address, 3),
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
 * Opcode: B0
 * Instruction: MOV r8 imm8
 */
export
class MovB0Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode
    cpu.al(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov al, {:#04x}", value)};
  };
};


/**
 * Opcode: B1
 * Instruction: MOV r8 imm8
 */
export
class MovB1Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode
    cpu.cl(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov cl, {:#04x}", value)};
  };
};


/**
 * Opcode: B2
 * Instruction: MOV r8 imm8
 */
export
class MovB2Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode
    cpu.dl(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov dl, {:#04x}", value)};
  };
};


/**
 * Opcode: B3
 * Instruction: MOV r8 imm8
 */
export
class MovB3Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode
    cpu.bl(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov bl, {:#04x}", value)};
  };
};


/**
 * Opcode: B4
 * Instruction: MOV r8 imm8
 */
export
class MovB4Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode
    cpu.ah(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov ah, {:#04x}", value)};
  };
};


/**
 * Opcode: B5
 * Instruction: MOV r8 imm8
 */
export
class MovB5Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode
    cpu.ch(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov ch, {:#04x}", value)};
  };
};


/**
 * Opcode: B6
 * Instruction: MOV r8 imm8
 */
export
class MovB6Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode
    cpu.dh(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov dh, {:#04x}", value)};
  };
};


/**
 * Opcode: B7
 * Instruction: MOV r8 imm8
 */
export
class MovB7Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode
    cpu.bh(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 8-bit value
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov bh, {:#04x}", value)};
  };
};


/**
 * Opcode: B8
 * Instruction: MOV r16/32 imm16/32
 */
export
class MovB8Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.ax(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov ax, {:#06x}", value)};
  };
};


/**
 * Opcode: B9
 * Instruction: MOV r16/32 imm16/32
 */
export
class MovB9Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.cx(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov cx, {:#06x}", value)};
  };
};


/**
 * Opcode: BA
 * Instruction: MOV r16/32 imm16/32
 */
export
class MovBaInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.dx(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov dx, {:#06x}", value)};
  };
};


/**
 * Opcode: BB
 * Instruction: MOV r16/32 imm16/32
 */
export
class MovBbInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.bx(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov bx, {:#06x}", value)};
  };
};


/**
 * Opcode: BC
 * Instruction: MOV r16/32 imm16/32
 */
export
class MovBcInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.sp(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov sp, {:#06x}", value)};
  };
};


/**
 * Opcode: BD
 * Instruction: MOV r16/32 imm16/32
 */
export
class MovBdInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.bp(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov bp, {:#06x}", value)};
  };
};


/**
 * Opcode: BE
 * Instruction: MOV r16/32 imm16/32
 */
export
class MovBeInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.si(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov si, {:#06x}", value)};
  };
};


/**
 * Opcode: BF
 * Instruction: MOV r16/32 imm16/32
 */
export
class MovBfInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.di(value);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Immediate 16-bit value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("mov di, {:#06x}", value)};
  };
};
}

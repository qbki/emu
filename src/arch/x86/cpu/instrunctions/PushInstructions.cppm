module;
#include <format>
export module arch.x86.push_instructions;

import arch.x86.cpu;
import arch.x86.instruction;
import utils.cpu;
import utils.flow;

namespace arch::x86 {

/**
 * Opcode: 50
 * Instruction: PUSH r16/32
 */
export
class Push50Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.push_stack_16(cpu.ax());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "push ax"};
  };
};


/**
 * Opcode: 51
 * Instruction: PUSH r16/32
 */
export
class Push51Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.push_stack_16(cpu.cx());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "push cx"};
  };
};


/**
 * Opcode: 52
 * Instruction: PUSH r16/32
 */
export
class Push52Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.push_stack_16(cpu.dx());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "push dx"};
  };
};


/**
 * Opcode: 53
 * Instruction: PUSH r16/32
 */
export
class Push53Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.push_stack_16(cpu.bx());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "push bx"};
  };
};


/**
 * Opcode: 54
 * Instruction: PUSH r16/32
 */
export
class Push54Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.push_stack_16(cpu.sp());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "push sp"};
  };
};


/**
 * Opcode: 55
 * Instruction: PUSH r16/32
 */
export
class Push55Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.push_stack_16(cpu.bp());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "push bp"};
  };
};


/**
 * Opcode: 56
 * Instruction: PUSH r16/32
 */
export
class Push56Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.push_stack_16(cpu.si());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "push si"};
  };
};


/**
 * Opcode: 57
 * Instruction: PUSH r16/32
 */
export
class Push57Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.push_stack_16(cpu.di());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "push di"};
  };
};


/**
 * Opcode: 68
 * Instruction: PUSH imm16/32
 */
export
class Push68Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // value
    auto value = cpu.get_mem_word();
    cpu.push_stack_16(value);
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // value
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 3),
            std::format("push {:#06x}", value)};
  };
};
}

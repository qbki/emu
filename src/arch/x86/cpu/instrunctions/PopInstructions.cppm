export module arch.x86.pop_instructions;

import arch.x86.cpu;
import arch.x86.instruction;
import utils.cpu;
import utils.flow;

namespace arch::x86 {

/**
 * Opcode: 58
 * Instruction: POP r16/32
 */
export
class Pop58Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.ax(cpu.pop_stack_16());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "pop ax"};
  };
};


/**
 * Opcode: 59
 * Instruction: POP r16/32
 */
export
class Pop59Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.cx(cpu.pop_stack_16());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "pop cx"};
  };
};


/**
 * Opcode: 52
 * Instruction: POP r16/32
 */
export
class Pop5aInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.dx(cpu.pop_stack_16());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "pop dx"};
  };
};


/**
 * Opcode: 5b
 * Instruction: POP r16/32
 */
export
class Pop5bInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.bx(cpu.pop_stack_16());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "pop bx"};
  };
};


/**
 * Opcode: 5c
 * Instruction: POP r16/32
 */
export
class Pop5cInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.sp(cpu.pop_stack_16());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "pop sp"};
  };
};


/**
 * Opcode: 5d
 * Instruction: POP r16/32
 */
export
class Pop5dInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.bp(cpu.pop_stack_16());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "pop bp"};
  };
};


/**
 * Opcode: 5e
 * Instruction: POP r16/32
 */
export
class Pop5eInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.si(cpu.pop_stack_16());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "pop si"};
  };
};


/**
 * Opcode: 5f
 * Instruction: POP r16/32
 */
export
class Pop5fInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.di(cpu.pop_stack_16());
    cpu.inc_ip(); // Next opcode
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Next opcode
    return {start_address,
            cpu.get_opcodes(start_address, 1),
            "pop di"};
  };
};
}

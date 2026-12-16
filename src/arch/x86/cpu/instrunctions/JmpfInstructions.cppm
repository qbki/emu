module;
#include <format>
export module arch.x86.jmpf_instructions;

import arch.x86.cpu;
import arch.x86.instruction;
import utils.cpu;
import utils.flow;

namespace arch::x86 {

/**
 * Opcode: EA
 * Instruction: JMPF ptr16:16/32
 */
export class JmpfEaInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // ptr
    auto offset = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip();
    auto segment = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.ip(segment * 16 + offset);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // ptr
    auto offset = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip();
    auto segment = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 5),
            std::format("jmpf {:#06x}:{:#06x}:", segment, offset)};
  };
};

}

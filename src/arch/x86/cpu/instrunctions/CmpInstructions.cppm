module;
#include <format>
export module arch.x86.cmp_instructions;

import arch.x86.cpu;
import arch.x86.instruction;
import utils.cpu;
import utils.flow;

namespace arch::x86 {

/**
 * Instruction: CMP AL imm8
 */
export
class Cmp3cInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // imm8
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode
    int cmp_result = cpu.al() - value;
    cpu.zf(cmp_result == 0);
    cpu.sf(cmp_result < 0);
    cpu.cf(cpu.al() < value);
    cpu.of(cmp_result & ~0xff);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip();
    auto value = cpu.get_mem_word();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("cmp al, {:#04x}", value)};
  };
};

}

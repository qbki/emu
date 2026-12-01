module;
#include <format>
export module arch.x86.call_instructions;

import arch.x86.cpu;
import arch.x86.instruction;
import utils.cpu;
import utils.flow;

namespace arch::x86 {

/**
 * Opcode: E8
 * Instruction: CALL rel16/32
 */
export
class CallE8Instruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // rel16
    auto address = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode
    cpu.push_stack_16(cpu.ip());
    cpu.ip(cpu.ip() + address);
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Function code
    auto value = cpu.get_mem_word();
    cpu.inc_ip();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 3),
            std::format("call {:#06x}", value)};
  };
};

}

module;
#include <format>
#include <cmath>
export module arch.x86.int_instructions;

import arch.x86.cpu;
import arch.x86.instruction;
import utils.cpu;
import utils.flow;

namespace arch::x86 {

/**
 * Opcode: CD
 * Instruction: INT imm8 eFlags
 */
export
class IntCdInstruction : public Instruction {
public:
  void execute(CPU& cpu) const override {
    cpu.inc_ip(); // Function code
    auto code = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    switch (code) {
      case 0x10:
        switch (cpu.ah()) {
          case 0x03:
            cpu.ax(0);
            cpu.ch(0); // Start scan line
            cpu.dh(0); // Row
            cpu.dl(0); // Column
          default:
            // noop;
            break;
        }
        break;
      case 0x13:
        switch (cpu.ah()) {
          case 0x02: { // Read
            // TODO Do it right
            auto size = cpu.al(); // Number of sectors to read
            auto sector = cpu.cl(); // Sector number
            auto target = (static_cast<int>(cpu.es()) << 4) + cpu.bx();
            auto end = std::min(cpu.drive().size(), sector + size * 512ul);
            std::copy(cpu.drive().begin(), cpu.drive().begin() + end, cpu.memory().begin() + target);
            cpu.ah(0); // Status code (0 on success)
            cpu.al(0); // Number of sectors actually transferred
          }
          default:
            // noop;
            break;
        }
        break;
      default:
        utils::die(std::format("Instruction 'int {:#04x}' is not implemented", code));
        break;
    }
  }


  [[nodiscard]] OutFormat format(CPU& cpu) const override {
    auto start_address = cpu.ip();
    cpu.inc_ip(); // Function code
    auto value = cpu.get_mem_byte();
    cpu.inc_ip(); // Next opcode

    return {start_address,
            cpu.get_opcodes(start_address, 2),
            std::format("int {:#04x}", value)};
  };
};

}

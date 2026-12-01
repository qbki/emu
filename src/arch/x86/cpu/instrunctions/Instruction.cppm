module;
#include <cstdint>
#include <string>
#include <vector>
export module arch.x86.instruction;

import arch.x86.cpu;
import utils.flow;

namespace arch::x86 {

export
class Instruction {
public:
  /**
   * Start address, opcodes, and instruction string
   */
  using OutFormat = std::tuple<std::uint64_t, std::vector<std::uint8_t>, std::string>;

  Instruction() = default;
  Instruction(const Instruction&) = default;
  Instruction(Instruction&&) = delete;
  Instruction& operator=(const Instruction&) = default;
  Instruction& operator=(Instruction&&) = delete;
  virtual ~Instruction() = default;

  virtual void execute(CPU& cpu) const = 0;
  [[nodiscard]] virtual OutFormat format(CPU& cpu) const = 0;
};

}

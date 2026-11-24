module;
#include <string>
export module arch.x86.instruction;

import arch.x86.cpu;
import utils.flow;

namespace arch::x86 {

export
class Instruction {
public:
  /**
   * Start address, size and instruction string
   */
  using OutFormat = std::tuple<std::uint64_t, std::uint8_t, std::string>;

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

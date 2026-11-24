module;
#include <format>
#include <memory>
#include <unordered_map>
export module arch.x86.utils.tick;

import arch.x86.cpu;
import arch.x86.instruction;
import arch.x86.mov_instructions;
import arch.x86.xor_instructions;

namespace arch::x86 {

std::unordered_map<std::uint32_t, std::unique_ptr<Instruction>> get_instructions() {
  std::unordered_map<std::uint32_t, std::unique_ptr<Instruction>> opcode_mapping {};
  opcode_mapping.insert({0x31, std::make_unique<Xor31Instruction>()});
  opcode_mapping.insert({0x32, std::make_unique<Xor32Instruction>()});
  opcode_mapping.insert({0x80, std::make_unique<Mov80Instruction>()});
  opcode_mapping.insert({0x8a, std::make_unique<Mov8aInstruction>()});
  opcode_mapping.insert({0x8e, std::make_unique<Mov8eInstruction>()});
  return opcode_mapping;
}


export
void tick(CPU& cpu) {
  static auto opcode_mapping = get_instructions();

  auto opcode = cpu.get_mem_byte();
  if (opcode_mapping.contains(opcode)) {
    opcode_mapping.at(opcode)->execute(cpu);
  }
}


export
std::vector<Instruction::OutFormat> format(CPU& cpu) {
  std::vector<Instruction::OutFormat> result {};
  static auto opcode_mapping = get_instructions();

  auto mem_size = cpu.memory().size();
  while (cpu.ip() < mem_size) {
    auto opcode = cpu.get_mem_byte();
    if (opcode_mapping.contains(opcode)) {
      result.push_back(opcode_mapping.at(opcode)->format(cpu));
    } else {
      result.emplace_back(cpu.ip(), 1, std::format("db {:#04x}", cpu.get_mem_byte()));
      cpu.inc_ip();
    }
  }

  return result;
}

}

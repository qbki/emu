module;
#include <format>
#include <memory>
#include <unordered_map>
export module arch.x86.utils.tick;

import arch.x86.cpu;
import arch.x86.instruction;
import arch.x86.call_instructions;
import arch.x86.cmp_instructions;
import arch.x86.int_instructions;
import arch.x86.jmpf_instructions;
import arch.x86.lodsb_instructions;
import arch.x86.mov_instructions;
import arch.x86.pop_instructions;
import arch.x86.push_instructions;
import arch.x86.ret_instructions;
import arch.x86.xor_instructions;

namespace arch::x86 {

std::unordered_map<std::uint32_t, std::unique_ptr<Instruction>> get_instructions() {
  std::unordered_map<std::uint32_t, std::unique_ptr<Instruction>> opcode_mapping {};
  opcode_mapping.insert({0x31, std::make_unique<Xor31Instruction>()});
  opcode_mapping.insert({0x32, std::make_unique<Xor32Instruction>()});
  opcode_mapping.insert({0x3c, std::make_unique<Cmp3cInstruction>()});
  opcode_mapping.insert({0x50, std::make_unique<Push50Instruction>()});
  opcode_mapping.insert({0x51, std::make_unique<Push51Instruction>()});
  opcode_mapping.insert({0x52, std::make_unique<Push52Instruction>()});
  opcode_mapping.insert({0x53, std::make_unique<Push53Instruction>()});
  opcode_mapping.insert({0x54, std::make_unique<Push54Instruction>()});
  opcode_mapping.insert({0x55, std::make_unique<Push55Instruction>()});
  opcode_mapping.insert({0x56, std::make_unique<Push56Instruction>()});
  opcode_mapping.insert({0x57, std::make_unique<Push57Instruction>()});
  opcode_mapping.insert({0x58, std::make_unique<Pop58Instruction>()});
  opcode_mapping.insert({0x59, std::make_unique<Pop59Instruction>()});
  opcode_mapping.insert({0x5a, std::make_unique<Pop5aInstruction>()});
  opcode_mapping.insert({0x5b, std::make_unique<Pop5bInstruction>()});
  opcode_mapping.insert({0x5c, std::make_unique<Pop5cInstruction>()});
  opcode_mapping.insert({0x5d, std::make_unique<Pop5dInstruction>()});
  opcode_mapping.insert({0x5e, std::make_unique<Pop5eInstruction>()});
  opcode_mapping.insert({0x5f, std::make_unique<Pop5fInstruction>()});
  opcode_mapping.insert({0x68, std::make_unique<Push68Instruction>()});
  opcode_mapping.insert({0x8a, std::make_unique<Mov8aInstruction>()});
  opcode_mapping.insert({0x8b, std::make_unique<Mov8bInstruction>()});
  opcode_mapping.insert({0x8e, std::make_unique<Mov8eInstruction>()});
  opcode_mapping.insert({0xac, std::make_unique<LodsbAcInstruction>()});
  opcode_mapping.insert({0xb0, std::make_unique<MovB0Instruction>()});
  opcode_mapping.insert({0xb1, std::make_unique<MovB1Instruction>()});
  opcode_mapping.insert({0xb2, std::make_unique<MovB2Instruction>()});
  opcode_mapping.insert({0xb3, std::make_unique<MovB3Instruction>()});
  opcode_mapping.insert({0xb4, std::make_unique<MovB4Instruction>()});
  opcode_mapping.insert({0xb5, std::make_unique<MovB5Instruction>()});
  opcode_mapping.insert({0xb6, std::make_unique<MovB6Instruction>()});
  opcode_mapping.insert({0xb7, std::make_unique<MovB7Instruction>()});
  opcode_mapping.insert({0xb8, std::make_unique<MovB8Instruction>()});
  opcode_mapping.insert({0xb9, std::make_unique<MovB9Instruction>()});
  opcode_mapping.insert({0xba, std::make_unique<MovBaInstruction>()});
  opcode_mapping.insert({0xbb, std::make_unique<MovBbInstruction>()});
  opcode_mapping.insert({0xbc, std::make_unique<MovBcInstruction>()});
  opcode_mapping.insert({0xbd, std::make_unique<MovBdInstruction>()});
  opcode_mapping.insert({0xbe, std::make_unique<MovBeInstruction>()});
  opcode_mapping.insert({0xbf, std::make_unique<MovBfInstruction>()});
  opcode_mapping.insert({0xc3, std::make_unique<RetC3Instruction>()});
  opcode_mapping.insert({0xcd, std::make_unique<IntCdInstruction>()});
  opcode_mapping.insert({0xe8, std::make_unique<CallE8Instruction>()});
  opcode_mapping.insert({0xea, std::make_unique<JmpfEaInstruction>()});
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
      result.emplace_back(cpu.ip(),
                          std::vector<std::uint8_t> {cpu.get_mem_byte()},
                          std::format("db {:#04x}", cpu.get_mem_byte()));
      cpu.inc_ip();
    }
  }

  return result;
}

}

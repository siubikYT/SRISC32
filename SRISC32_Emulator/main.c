#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

enum {
  I_NOP = 0,
  I_HLT = 1,
  I_ADD = 2,
  I_SUB = 3,
  I_AND = 4,
  I_OR = 5,
  I_XOR = 6,
  I_MUL = 7,
  I_LSH = 8,
  I_RSH = 9,
  I_ADDI = 10,
  I_SUBI = 11,
  I_ANDI = 12,
  I_ORI = 13,
  I_XORI = 14,
  I_MULI = 15,
  I_LSHI = 16,
  I_RSHI = 17,
  I_LDI = 18,
  I_JMP = 19,
  I_BRH = 20,
  I_LOD = 21,
  I_STR = 22,
  I_LDPC = 23,
  I_JR = 24,
  I_JAL = 25,
  I_OUT = 26
};

enum {
  OP_ADD = 0,
  OP_SUB = 1,
  OP_AND = 2,
  OP_OR = 3,
  OP_XOR = 4,
  OP_MUL = 5,
  OP_LSH = 6,
  OP_RSH = 7,
  OP_ADDI = 8,
  OP_SUBI = 9,
  OP_ANDI = 10,
  OP_ORI = 11,
  OP_XORI = 12,
  OP_MULI = 13,
  OP_LSHI = 14,
  OP_RSHI = 15
};


enum {
  F_NZ = 0,
  F_Z = 1,
  F_NC = 2,
  F_C = 3
};

typedef struct {
  char buffer[1024];
} Screen;

typedef struct {
  uint32_t r[16];
  uint32_t pc;
  uint32_t f_reg[4];
} Registers;

typedef struct {
  uint8_t* data;
  size_t size;
} Memory;

typedef struct {
  uint64_t* data;
  size_t size;
} PROM;

typedef struct {
  Registers registers;
  Memory memory;
  PROM prom;
  Screen screen;
  uint8_t jmp_mode;
} CPU;

void CLEAR_F_REG(CPU* cpu) {
  cpu->registers.f_reg[F_NZ] = 0;
  cpu->registers.f_reg[F_Z] = 0;
  cpu->registers.f_reg[F_NC] = 0;
  cpu->registers.f_reg[F_C] = 0;
}

void ALU_OP_EXEC(CPU* cpu, uint8_t OP_TYPE, uint16_t rD, uint16_t rA, uint16_t rB) {
  switch (OP_TYPE) {
    case(OP_ADD): {
      CLEAR_F_REG(cpu);

      uint32_t res = cpu->registers.r[rA] + cpu->registers.r[rB];

      if (res < cpu->registers.r[rA]) {
        cpu->registers.f_reg[F_C] = 1;
      } else {
        cpu->registers.f_reg[F_NC] = 1;
      }

      if (res == 0) {
        cpu->registers.f_reg[F_Z] = 1;
      } else {
        cpu->registers.f_reg[F_NZ] = 1;
      }

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_SUB): {
      CLEAR_F_REG(cpu);

      uint32_t res = cpu->registers.r[rA] - cpu->registers.r[rB];

      if (res > cpu->registers.r[rA]) {
        cpu->registers.f_reg[F_C] = 1;
      } else {
        cpu->registers.f_reg[F_NC] = 1;
      }

      if (res == 0) {
        cpu->registers.f_reg[F_Z] = 1;
      } else {
        cpu->registers.f_reg[F_NZ] = 1;
      }

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_AND): {
      uint32_t res = cpu->registers.r[rA] & cpu->registers.r[rB];

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_OR): {
      uint32_t res = cpu->registers.r[rA] | cpu->registers.r[rB];

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_XOR): {
      uint32_t res = cpu->registers.r[rA] ^ cpu->registers.r[rB];

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_MUL): {
      uint32_t res = cpu->registers.r[rA] * cpu->registers.r[rB];

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_LSH): {
      uint32_t res = cpu->registers.r[rA] << cpu->registers.r[rB];

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_RSH): {
      uint32_t res = cpu->registers.r[rA] >> cpu->registers.r[rB];

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_ADDI): {
      CLEAR_F_REG(cpu);

      uint32_t res = cpu->registers.r[rD] + ((rA << 16) + rB);

      if (res < cpu->registers.r[rD]) {
        cpu->registers.f_reg[F_C] = 1;
      } else {
        cpu->registers.f_reg[F_NC] = 1;
      }

      if (res == 0) {
        cpu->registers.f_reg[F_Z] = 1;
      } else {
        cpu->registers.f_reg[F_NZ] = 1;
      }

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_SUBI): {
      CLEAR_F_REG(cpu);

      uint32_t res = cpu->registers.r[rD] - ((rA << 16) + rB);

      if (res > cpu->registers.r[rD]) {
        cpu->registers.f_reg[F_C] = 1;
      } else {
        cpu->registers.f_reg[F_NC] = 1;
      }

      if (res == 0) {
        cpu->registers.f_reg[F_Z] = 1;
      } else {
        cpu->registers.f_reg[F_NZ] = 1;
      }

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_ANDI): {
      uint32_t res = cpu->registers.r[rD] & ((rA << 16) + rB);

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_ORI): {
      uint32_t res = cpu->registers.r[rD] | ((rA << 16) + rB);

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_XORI): {
      uint32_t res = cpu->registers.r[rD] ^ ((rA << 16) + rB);

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_MULI): {
      uint32_t res = cpu->registers.r[rD] * ((rA << 16) + rB);

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_LSHI): {
      uint32_t res = cpu->registers.r[rD] << ((rA << 16) + rB);

      cpu->registers.r[rD] = res;
      break;
    }

    case(OP_RSHI): {
      uint32_t res = cpu->registers.r[rD] >> ((rA << 16) + rB);

      cpu->registers.r[rD] = res;
      break;
    }
  }
}

void DECODE_AND_EXECUTE_INSTRUCTION(CPU* cpu, uint16_t opcode, uint16_t rD, uint16_t rA, uint16_t rB) {
  switch (opcode) {
    case(I_NOP):
      break;

    case(I_HLT):
      exit(0);
      break;

    case(I_ADD):
      ALU_OP_EXEC(cpu, OP_ADD, rD, rA, rB);
      break;

    case(I_SUB):
      ALU_OP_EXEC(cpu, OP_SUB, rD, rA, rB);
      break;
    
    case(I_AND):
      ALU_OP_EXEC(cpu, OP_AND, rD, rA, rB);
      break;

    case(I_OR):
      ALU_OP_EXEC(cpu, OP_OR, rD, rA, rB);
      break;

    case(I_XOR):
      ALU_OP_EXEC(cpu, OP_XOR, rD, rA, rB);
      break;

    case(I_MUL):
      ALU_OP_EXEC(cpu, OP_MUL, rD, rA, rB);
      break;

    case(I_LSH):
      ALU_OP_EXEC(cpu, OP_LSH, rD, rA, rB);
      break;

    case(I_RSH):
      ALU_OP_EXEC(cpu, OP_RSH, rD, rA, rB);
      break;

    case(I_ADDI):
      ALU_OP_EXEC(cpu, OP_ADDI, rD, rA, rB);
      break;

    case(I_SUBI):
      ALU_OP_EXEC(cpu, OP_SUBI, rD, rA, rB);
      break;

    case(I_ANDI):
      ALU_OP_EXEC(cpu, OP_ANDI, rD, rA, rB);
      break;

    case(I_ORI):
      ALU_OP_EXEC(cpu, OP_ORI, rD, rA, rB);
      break;

    case(I_XORI):
      ALU_OP_EXEC(cpu, OP_XORI, rD, rA, rB);
      break;

    case(I_MULI):
      ALU_OP_EXEC(cpu, OP_MULI, rD, rA, rB);
      break;

    case(I_LSHI):
      ALU_OP_EXEC(cpu, OP_LSHI, rD, rA, rB);
      break;

    case(I_RSHI):
      ALU_OP_EXEC(cpu, OP_RSHI, rD, rA, rB);
      break;

    case(I_LDI):
      cpu->registers.r[rD] = ((rA << 16) + rB);
      break;

    case(I_JMP):
      cpu->registers.pc = ((rA << 16) + rB);
      break;

    case(I_BRH):
      if (cpu->registers.f_reg[rD]) {
        cpu->registers.pc = ((rA << 16) + rB);
      }

      break;

    case(I_LOD):
      cpu->registers.r[rD] = cpu->memory.data[cpu->registers.r[rA] + ((rB >> 8) & 0b11)];
      break;

    case(I_STR):
      cpu->memory.data[rA + ((rB >> 8) & 0b11)] = cpu->registers.r[rB];
      break;

    case(I_LDPC):
      cpu->registers.r[rD] = cpu->registers.pc;
      break;

    case(I_JR):
      cpu->registers.pc = cpu->registers.r[rB];
      break;

    case(I_JAL):
      cpu->registers.r[rD] = cpu->registers.pc;
      cpu->registers.pc = ((rA << 16) + rB);
      break;

    case(I_OUT):
      cpu->screen.buffer[(cpu->registers.r[rB] << 16) & 0xFFFF] = cpu->registers.r[rB] & 0xFFFF;
      printf("%s\n", cpu->screen.buffer);
      break;
  } 
}

void CPU_clock(CPU* cpu) {
  cpu->registers.r[0] = 0;
  uint64_t instruction = cpu->prom.data[cpu->registers.pc];

  cpu->registers.pc += 1;

  uint16_t opcode = (instruction >> 48) & 0xFFFF;
  uint16_t rD = (instruction >> 32) & 0xFFFF;
  uint16_t rA = (instruction >> 16) & 0xFFFF;
  uint16_t rB = (instruction) & 0xFFFF;

  DECODE_AND_EXECUTE_INSTRUCTION(cpu, opcode, rD, rA, rB);
}

int main(int argc, char* argv[]) {
  CPU cpu;
  cpu.memory.size = 16384;
  cpu.memory.data = calloc(cpu.memory.size, 1);

  cpu.prom.size = 16384;
  cpu.prom.data = calloc(cpu.prom.size, 8);

  cpu.registers.pc = 0;

  char* fileName = NULL;
  int clock_frq = 1000; // (Hz)

  if (argc > 1) {
    for (int i = 1; i < argc; i++) {
      if (strcmp(argv[i], "-i") == 0) {
        fileName = argv[i+1];
      } else if (strcmp(argv[i], "-f") == 0) {
        clock_frq = atoi(argv[i+1]); 
      }
    }
  }

  if (!fileName) {
    fprintf(stderr, "No input file specified\n");
    exit(0);
  }

  int fd = open(fileName, O_RDONLY);
  if (fd < 0) {
    perror("Open failed.");
    exit(1);
  }

  int index = 0;
  uint64_t tmp;

  while (read(fd, &tmp, 8) && index < cpu.prom.size) {
    cpu.prom.data[index] = __builtin_bswap64(tmp); 

    index++;
  }
  close(fd);

  while (1) {
    if (cpu.registers.pc > cpu.prom.size) cpu.registers.pc = 0;
    CPU_clock(&cpu);
    usleep((int)(1000000 / clock_frq));  // 1 KHz by default
  }

  free(cpu.memory.data);
  free(cpu.prom.data);

  return 0;
}

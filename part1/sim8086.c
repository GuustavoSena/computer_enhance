#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>


typedef uint8_t uint8;
typedef uint16_t uint16;

typedef struct {
  uint8 opcode;
  uint8 d;
  uint8 w;
  uint8 mod;
  uint8 reg;
  uint8 rm;
} Instruction;

const char* regs8[] = {"al", "cl", "dl", "bl", "ah", "ch", "dh", "bh"};
const char* regs16[] = {"ax", "cx", "dx", "bx", "sp", "bp", "si", "di"};

int get_bit(unsigned char byte, size_t i)
{
  return ((byte >> i) & 1);
}

void get_opcode_name(char *instruction_string, uint8 opcode)
{
  switch (opcode) {
    case 0b100010:
        strcpy(instruction_string, "mov");
        break;
    case 0b11111111:
        strcpy(instruction_string, "push");
        break;
    case 0b10001111:
        strcpy(instruction_string, "pop");
        break;
    default:
        strcpy(instruction_string, "opcode");
        break;
  }
}

void get_register_name(char *instruction_string, uint8 r, uint8 w) 
{
  strcat(instruction_string, (w == 0b0) ? regs8[r] : regs16[r]);
}

void build_instruction_string(char *instruction_string, Instruction instruction)
{
  get_opcode_name(instruction_string, instruction.opcode);
  strcat(instruction_string, " ");

  if(instruction.d == 0b1){
    get_register_name(instruction_string, instruction.reg, instruction.w);
    strcat(instruction_string, ", ");
    get_register_name(instruction_string, instruction.rm, instruction.w);
    strcat(instruction_string, "\n");
  }else{
    get_register_name(instruction_string, instruction.rm, instruction.w);
    strcat(instruction_string, ", ");
    get_register_name(instruction_string, instruction.reg, instruction.w);
    strcat(instruction_string, "\n");
  }
}

 int main(int argc, char *argv[])
 {
  FILE *write_f;
  write_f = fopen("disassembly.asm", "w");
  fputs("bits 16\n\n", write_f);

  FILE *read_f;
  unsigned char byte[2];
  read_f = fopen(argv[1], "rb");

  while(fread(byte, sizeof(char), 2, read_f) > 0){
    Instruction instruction;
    char instruction_string[64];
    
    instruction.opcode = ((byte[0] >> 2) & 0b111111);
    instruction.d      = ((byte[0] >> 1) & 0b1);
    instruction.w      = (byte[0] & 0b1);
    instruction.mod    = ((byte[1] >> 6) & 0b11);
    instruction.reg    = ((byte[1] >> 3) & 0b111);
    instruction.rm     = (byte[1] & 0b111);
    
    build_instruction_string(instruction_string, instruction);
    fputs(instruction_string, write_f);
  }
  fclose(read_f);
  fclose(write_f);
  return 0;
 }

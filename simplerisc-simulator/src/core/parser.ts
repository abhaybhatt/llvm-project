import type { Instruction, InstructionType, RegisterName } from '../types';

export class AssemblyParser {
  private labels: Map<string, number> = new Map();

  parse(assembly: string): Instruction[] {
    const lines = assembly.split('\n');
    const instructions: Instruction[] = [];
    let lineNumber = 0;

    // First pass: collect labels
    lines.forEach((line) => {
      const trimmed = line.trim();
      if (trimmed.endsWith(':')) {
        const label = trimmed.slice(0, -1);
        this.labels.set(label, lineNumber);
      } else if (trimmed && !trimmed.startsWith('#') && !trimmed.startsWith('.')) {
        lineNumber++;
      }
    });

    // Second pass: parse instructions
    lineNumber = 0;
    lines.forEach((line) => {
      const trimmed = line.trim();
      
      // Skip empty lines, comments, directives, and labels
      if (!trimmed || trimmed.startsWith('#') || trimmed.startsWith('.') || trimmed.endsWith(':')) {
        return;
      }

      const instruction = this.parseInstruction(trimmed, lineNumber);
      if (instruction) {
        instructions.push(instruction);
        lineNumber++;
      }
    });

    return instructions;
  }

  private parseInstruction(line: string, lineNumber: number): Instruction | null {
    // Remove comments
    const codeOnly = line.split('#')[0].trim();
    if (!codeOnly) return null;

    // Split by whitespace and commas
    const parts = codeOnly.split(/[\s,]+/).filter(p => p);
    if (parts.length === 0) return null;

    const opcode = parts[0].toUpperCase() as InstructionType;
    const instruction: Instruction = {
      type: opcode,
      line: lineNumber,
      rawText: line,
    };

    // Parse based on instruction type
    switch (opcode) {
      case 'ADD':
      case 'SUB':
      case 'MUL':
      case 'AND':
      case 'OR':
      case 'XOR':
        // Format: OP dest, src1, src2
        if (parts.length >= 4) {
          instruction.dest = parts[1] as RegisterName;
          instruction.src1 = this.parseOperand(parts[2]);
          instruction.src2 = this.parseOperand(parts[3]);
        }
        break;

      case 'LSL':
      case 'LSR':
      case 'ASR':
        // Format: OP dest, src, amount
        if (parts.length >= 4) {
          instruction.dest = parts[1] as RegisterName;
          instruction.src1 = this.parseOperand(parts[2]);
          instruction.src2 = this.parseOperand(parts[3]);
        }
        break;

      case 'MOV':
        // Format: MOV dest, src/immediate
        if (parts.length >= 3) {
          instruction.dest = parts[1] as RegisterName;
          instruction.src1 = this.parseOperand(parts[2]);
        }
        break;

      case 'NOT':
        // Format: NOT dest, src
        if (parts.length >= 3) {
          instruction.dest = parts[1] as RegisterName;
          instruction.src1 = this.parseOperand(parts[2]);
        }
        break;

      case 'CMP':
        // Format: CMP src1, src2
        if (parts.length >= 3) {
          instruction.src1 = this.parseOperand(parts[1]);
          instruction.src2 = this.parseOperand(parts[2]);
        }
        break;

      case 'B':
        // Format: B label
        if (parts.length >= 2) {
          instruction.label = parts[1];
        }
        break;

      case 'RET':
        // No operands
        break;

      default:
        console.warn(`Unknown instruction: ${opcode}`);
        return null;
    }

    return instruction;
  }

  private parseOperand(operand: string): RegisterName | number {
    // Check if it's a register
    if (operand.startsWith('r') && /^r\d+$/.test(operand)) {
      return operand as RegisterName;
    }

    // Check if it's a number (decimal or hex)
    if (operand.startsWith('0x')) {
      return parseInt(operand, 16);
    }

    const num = parseInt(operand, 10);
    if (!isNaN(num)) {
      return num;
    }

    // Default to treating as register
    return operand as RegisterName;
  }

  getLabelAddress(label: string): number | undefined {
    return this.labels.get(label);
  }
}

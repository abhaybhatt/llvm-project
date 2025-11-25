import type { Instruction, Registers, RegisterName, SimulatorStatus, ExecutionStep } from '../types';
import { AssemblyParser } from './parser';

export class SimpleRiscVM {
  private registers: Registers;
  private previousRegisters: Registers;
  private instructions: Instruction[];
  private parser: AssemblyParser;
  private pc: number = 0;
  private status: SimulatorStatus = 'idle';
  private history: ExecutionStep[] = [];
  private cycle: number = 0;
  private changedRegisters: Set<string> = new Set();

  constructor() {
    this.registers = this.initializeRegisters();
    this.previousRegisters = this.initializeRegisters();
    this.instructions = [];
    this.parser = new AssemblyParser();
  }

  private initializeRegisters(): Registers {
    return {
      r0: 0, r1: 0, r2: 0, r3: 0,
      r4: 0, r5: 0, r6: 0, r7: 0,
      r8: 0, r9: 0, r10: 0, r11: 0,
      r12: 0, r13: 0, r14: 0x1000, r15: 0,
      flags: { E: 0, GT: 0 }
    };
  }

  loadAssembly(assembly: string): void {
    this.instructions = this.parser.parse(assembly);
    this.reset();
  }

  reset(): void {
    this.registers = this.initializeRegisters();
    this.previousRegisters = this.initializeRegisters();
    this.pc = 0;
    this.status = 'idle';
    this.history = [];
    this.cycle = 0;
    this.changedRegisters.clear();
  }

  step(): boolean {
    if (this.pc >= this.instructions.length) {
      this.status = 'finished';
      return false;
    }

    // Save previous state
    this.previousRegisters = { ...this.registers, flags: { ...this.registers.flags } };
    this.changedRegisters.clear();

    const instruction = this.instructions[this.pc];
    this.executeInstruction(instruction);
    
    // Track changes and add to history
    this.trackChanges();
    this.addToHistory(instruction);
    this.cycle++;
    
    return this.status !== 'finished';
  }

  run(): void {
    this.status = 'running';
    while (this.step() && this.status === 'running') {
      // Continue execution
    }
  }

  private executeInstruction(instr: Instruction): void {
    switch (instr.type) {
      case 'ADD':
        this.executeAdd(instr);
        break;
      case 'SUB':
        this.executeSub(instr);
        break;
      case 'MUL':
        this.executeMul(instr);
        break;
      case 'AND':
        this.executeAnd(instr);
        break;
      case 'OR':
        this.executeOr(instr);
        break;
      case 'XOR':
        this.executeXor(instr);
        break;
      case 'NOT':
        this.executeNot(instr);
        break;
      case 'LSL':
        this.executeLsl(instr);
        break;
      case 'LSR':
        this.executeLsr(instr);
        break;
      case 'ASR':
        this.executeAsr(instr);
        break;
      case 'MOV':
        this.executeMov(instr);
        break;
      case 'CMP':
        this.executeCmp(instr);
        break;
      case 'B':
        this.executeBranch(instr);
        return; // Don't increment PC
      case 'RET':
        this.status = 'finished';
        return;
      default:
        console.error(`Unknown instruction: ${instr.type}`);
    }
    this.pc++;
  }

  private getValue(operand: RegisterName | number | undefined): number {
    if (operand === undefined) return 0;
    if (typeof operand === 'number') return operand;
    const value = this.registers[operand];
    console.log(`getValue(${operand}) = ${value}`);
    return value;
  }

  private setValue(reg: RegisterName | undefined, value: number): void {
    if (!reg) return;
    this.registers[reg] = value & 0xFFFFFFFF; // Keep 32-bit
  }

  private executeAdd(instr: Instruction): void {
    console.log("executeAdd instruction:", instr);
    const src1 = this.getValue(instr.src1 as RegisterName | number);
    const src2 = this.getValue(instr.src2 as RegisterName | number);
    console.log("executeAdd: src1 =", src1, ", src2 =", src2, ", result =", src1 + src2);
    this.setValue(instr.dest, src1 + src2);
  }

  private executeSub(instr: Instruction): void {
    const src1 = this.getValue(instr.src1 as RegisterName | number);
    const src2 = this.getValue(instr.src2 as RegisterName | number);
    this.setValue(instr.dest, src1 - src2);
  }

  private executeMul(instr: Instruction): void {
    const src1 = this.getValue(instr.src1 as RegisterName | number);
    const src2 = this.getValue(instr.src2 as RegisterName | number);
    this.setValue(instr.dest, src1 * src2);
  }

  private executeAnd(instr: Instruction): void {
    const src1 = this.getValue(instr.src1 as RegisterName | number);
    const src2 = this.getValue(instr.src2 as RegisterName | number);
    this.setValue(instr.dest, src1 & src2);
  }

  private executeOr(instr: Instruction): void {
    const src1 = this.getValue(instr.src1 as RegisterName | number);
    const src2 = this.getValue(instr.src2 as RegisterName | number);
    this.setValue(instr.dest, src1 | src2);
  }

  private executeXor(instr: Instruction): void {
    const src1 = this.getValue(instr.src1 as RegisterName | number);
    const src2 = this.getValue(instr.src2 as RegisterName | number);
    this.setValue(instr.dest, src1 ^ src2);
  }

  private executeNot(instr: Instruction): void {
    const src = this.getValue(instr.src1 as RegisterName | number);
    this.setValue(instr.dest, ~src);
  }

  private executeLsl(instr: Instruction): void {
    const src = this.getValue(instr.src1 as RegisterName | number);
    const amount = this.getValue(instr.src2 as RegisterName | number);
    this.setValue(instr.dest, src << amount);
  }

  private executeLsr(instr: Instruction): void {
    const src = this.getValue(instr.src1 as RegisterName | number);
    const amount = this.getValue(instr.src2 as RegisterName | number);
    this.setValue(instr.dest, src >>> amount);
  }

  private executeAsr(instr: Instruction): void {
    const src = this.getValue(instr.src1 as RegisterName | number);
    const amount = this.getValue(instr.src2 as RegisterName | number);
    this.setValue(instr.dest, src >> amount);
  }

  private executeMov(instr: Instruction): void {
    const value = this.getValue(instr.src1 as RegisterName | number);
    this.setValue(instr.dest, value);
  }

  private executeCmp(instr: Instruction): void {
    const src1 = this.getValue(instr.src1 as RegisterName | number);
    const src2 = this.getValue(instr.src2 as RegisterName | number);
    this.registers.flags.E = (src1 === src2) ? 1 : 0;
    this.registers.flags.GT = (src1 > src2) ? 1 : 0;
  }

  private executeBranch(instr: Instruction): void {
    if (instr.label) {
      const targetLine = this.parser.getLabelAddress(instr.label);
      if (targetLine !== undefined) {
        this.pc = targetLine;
      } else {
        console.error(`Label not found: ${instr.label}`);
        this.pc++;
      }
    } else {
      this.pc++;
    }
  }

  // Getters
  getRegisters(): Registers {
    return { ...this.registers };
  }

  getRegister(name: RegisterName): number {
    return this.registers[name];
  }

  setRegister(name: RegisterName, value: number): void {
    this.registers[name] = value & 0xFFFFFFFF;
  }

  getInstructions(): Instruction[] {
    return this.instructions;
  }

  getCurrentLine(): number {
    return this.pc;
  }

  getStatus(): SimulatorStatus {
    return this.status;
  }

  pause(): void {
    this.status = 'paused';
  }

  private trackChanges(): void {
    // Compare current registers with previous to find changes
    (Object.keys(this.registers) as (keyof Registers)[]).forEach(key => {
      if (key === 'flags') {
        if (this.registers.flags.E !== this.previousRegisters.flags.E ||
            this.registers.flags.GT !== this.previousRegisters.flags.GT) {
          this.changedRegisters.add('flags');
        }
      } else if (this.registers[key] !== this.previousRegisters[key]) {
        this.changedRegisters.add(key);
      }
    });
  }

  private addToHistory(instruction: Instruction): void {
    const registerChanges: Partial<Registers> = {};
    
    // Collect changed registers
    this.changedRegisters.forEach(reg => {
      if (reg === 'flags') {
        registerChanges.flags = { ...this.registers.flags };
      } else {
        const regKey = reg as RegisterName;
        (registerChanges as any)[regKey] = this.registers[regKey];
      }
    });

    const step: ExecutionStep = {
      cycle: this.cycle,
      instruction,
      stage: 'EX', // For now, just mark as execute stage
      registerChanges,
      description: this.getInstructionDescription(instruction),
    };

    this.history.push(step);
  }

  private getInstructionDescription(instr: Instruction): string {
    switch (instr.type) {
      case 'ADD':
        return `Add ${instr.src1} and ${instr.src2}, store in ${instr.dest}`;
      case 'SUB':
        return `Subtract ${instr.src2} from ${instr.src1}, store in ${instr.dest}`;
      case 'MUL':
        return `Multiply ${instr.src1} and ${instr.src2}, store in ${instr.dest}`;
      case 'MOV':
        return `Move ${instr.src1} to ${instr.dest}`;
      case 'LSL':
        return `Logical shift left ${instr.src1} by ${instr.src2}, store in ${instr.dest}`;
      case 'LSR':
        return `Logical shift right ${instr.src1} by ${instr.src2}, store in ${instr.dest}`;
      case 'CMP':
        return `Compare ${instr.src1} with ${instr.src2}`;
      case 'B':
        return `Branch to ${instr.label}`;
      case 'RET':
        return 'Return from function';
      default:
        return `Execute ${instr.type}`;
    }
  }

  getHistory(): ExecutionStep[] {
    return [...this.history];
  }

  getChangedRegisters(): Set<string> {
    return new Set(this.changedRegisters);
  }
}

// Core types for SimpleRisc Simulator

export type RegisterName = 
  | 'r0' | 'r1' | 'r2' | 'r3' | 'r4' | 'r5' | 'r6' | 'r7'
  | 'r8' | 'r9' | 'r10' | 'r11' | 'r12' | 'r13' | 'r14' | 'r15';

export type InstructionType =
  // Arithmetic
  | 'ADD' | 'SUB' | 'MUL'
  // Bitwise
  | 'AND' | 'OR' | 'XOR' | 'NOT'
  // Shift
  | 'LSL' | 'LSR' | 'ASR'
  // Move
  | 'MOV'
  // Control
  | 'RET' | 'B'
  // Compare
  | 'CMP'
  // Memory (future)
  | 'LD' | 'ST';

export interface Instruction {
  type: InstructionType;
  line: number;
  rawText: string;
  dest?: RegisterName;
  src1?: RegisterName | number;
  src2?: RegisterName | number;
  immediate?: number;
  label?: string;
}

export interface Registers {
  r0: number;
  r1: number;
  r2: number;
  r3: number;
  r4: number;
  r5: number;
  r6: number;
  r7: number;
  r8: number;
  r9: number;
  r10: number;
  r11: number;
  r12: number;
  r13: number;
  r14: number; // SP
  r15: number; // PC
  flags: {
    E: number;  // Equal
    GT: number; // Greater Than
  };
}

export interface PipelineStage {
  instruction: Instruction | null;
  cycle: number;
}

export interface Pipeline {
  IF: PipelineStage;   // Instruction Fetch
  ID: PipelineStage;   // Instruction Decode
  EX: PipelineStage;   // Execute
  MEM: PipelineStage;  // Memory Access
  WB: PipelineStage;   // Write Back
}

export type HazardType = 'RAW' | 'WAR' | 'WAW' | 'CONTROL' | 'STRUCTURAL';

export interface Hazard {
  type: HazardType;
  register?: RegisterName;
  instruction1: number; // line number
  instruction2: number; // line number
  severity: 'stall' | 'forward' | 'flush';
  description: string;
}

export interface ExecutionStep {
  cycle: number;
  instruction: Instruction;
  stage: 'IF' | 'ID' | 'EX' | 'MEM' | 'WB';
  registerChanges: Partial<Registers>;
  description: string;
}

export type SimulatorStatus = 'idle' | 'running' | 'paused' | 'finished' | 'error';

export interface SimulatorState {
  registers: Registers;
  instructions: Instruction[];
  currentLine: number;
  cycle: number;
  status: SimulatorStatus;
  pipeline: Pipeline;
  hazards: Hazard[];
  history: ExecutionStep[];
  pipelineMode: boolean;
}

import type { Instruction } from './index';

export type PipelineStage = 'IF' | 'ID' | 'EX' | 'MEM' | 'WB';

export interface PipelineEntry {
  instruction: Instruction;
  instructionIndex: number;
  stage: PipelineStage;
  cycle: number;
  isStalled: boolean;
  isBubble: boolean;
}

export interface PipelineState {
  cycles: (PipelineEntry | null)[][];  // cycles[cycleNum][stageNum]
  currentCycle: number;
  hazards: RAWHazard[];
}

export interface RAWHazard {
  producerIndex: number;
  consumerIndex: number;
  register: string;
  detectedAtCycle: number;
  resolved: boolean;
}

export const STAGE_ORDER: PipelineStage[] = ['IF', 'ID', 'EX', 'MEM', 'WB'];
export const STAGE_NAMES = {
  IF: 'Instruction Fetch',
  ID: 'Instruction Decode',
  EX: 'Execute',
  MEM: 'Memory Access',
  WB: 'Write Back'
};

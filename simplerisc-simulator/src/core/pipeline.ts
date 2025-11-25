import type { Instruction } from '../types';
import type { PipelineEntry, RAWHazard, PipelineState } from '../types/pipeline';
import { STAGE_ORDER } from '../types/pipeline';

export class PipelineSimulator {
  private instructions: Instruction[];
  private pipelineGrid: (PipelineEntry | null)[][]; // [cycle][stage]
  private currentCycle: number;
  private hazards: RAWHazard[];
  private instructionPointer: number;
  private activeInstructions: Map<number, number>; // instructionIndex -> current stage index

  constructor() {
    this.instructions = [];
    this.pipelineGrid = [];
    this.currentCycle = 0;
    this.hazards = [];
    this.instructionPointer = 0;
    this.activeInstructions = new Map();
  }

  loadInstructions(instructions: Instruction[]): void {
    console.log("Pipeline: Loading", instructions.length, "instructions");
    this.instructions = instructions;
    this.reset();
  }

  reset(): void {
    this.pipelineGrid = [];
    this.currentCycle = 0;
    this.hazards = [];
    this.instructionPointer = 0;
    this.activeInstructions = new Map();
  }

  // Detect RAW hazard between two instructions
  private detectRAWHazard(producerIdx: number, consumerIdx: number): string | null {
    if (producerIdx >= consumerIdx) return null;
    
    const producer = this.instructions[producerIdx];
    const consumer = this.instructions[consumerIdx];
    
    if (!producer || !consumer) return null;

    // Check if producer writes to a register that consumer reads
    const producerWrites = producer.dest;
    const consumerReads = [consumer.src1, consumer.src2].filter(s => s && typeof s === 'string') as string[];

    for (const readReg of consumerReads) {
      if (readReg === producerWrites) {
        return readReg;
      }
    }

    return null;
  }

  // Check if instruction in ID stage needs to stall due to RAW hazard
  private needsStallInID(instructionIdx: number): boolean {
    // Check all active instructions in the pipeline
    for (const [activeIdx, stageIdx] of this.activeInstructions.entries()) {
      if (activeIdx >= instructionIdx) continue;

      const hazardReg = this.detectRAWHazard(activeIdx, instructionIdx);
      if (hazardReg) {
        // RAW hazard detected
        // Check if producer has reached WB stage (stage 4)
        if (stageIdx < 4) {
          // Producer hasn't written back yet, need to stall
          console.log(`RAW Hazard: Instruction ${instructionIdx} reads ${hazardReg} from ${activeIdx} (stage ${STAGE_ORDER[stageIdx]})`);
          
          // Record hazard
          const existingHazard = this.hazards.find(
            h => h.producerIndex === activeIdx && h.consumerIndex === instructionIdx
          );
          
          if (!existingHazard) {
            this.hazards.push({
              producerIndex: activeIdx,
              consumerIndex: instructionIdx,
              register: hazardReg,
              detectedAtCycle: this.currentCycle,
              resolved: false
            });
          }
          
          return true; // Need to stall in ID
        }
      }
    }
    return false;
  }

  // Advance pipeline by one cycle
  stepCycle(): boolean {
    // Initialize new cycle row
    const cycleRow: (PipelineEntry | null)[] = [null, null, null, null, null];

    // Check if instruction in ID stage (stage 1) has a data hazard
    let stallIDStage = false;
    let stalledInstrIdx = -1;
    
    for (const [instrIdx, stageIdx] of this.activeInstructions.entries()) {
      if (stageIdx === 1) { // In ID/OF stage
        if (this.needsStallInID(instrIdx)) {
          stallIDStage = true;
          stalledInstrIdx = instrIdx;
          break;
        }
      }
    }

    // Move existing instructions forward (from WB to IF)
    const instructionsToMove = Array.from(this.activeInstructions.entries())
      .sort((a, b) => b[1] - a[1]); // Sort by stage (reverse order)

    for (const [instrIdx, stageIdx] of instructionsToMove) {
      const instr = this.instructions[instrIdx];
      
      if (stageIdx === 4) {
        // Instruction leaving WB stage
        this.activeInstructions.delete(instrIdx);
        
        // Mark hazards as resolved
        this.hazards.forEach(h => {
          if (h.producerIndex === instrIdx) {
            h.resolved = true;
          }
        });
      } else if (stageIdx === 1 && stallIDStage && instrIdx === stalledInstrIdx) {
        // DATA-LOCK: Instruction stalled in ID stage, keep it there
        cycleRow[1] = {
          instruction: instr,
          instructionIndex: instrIdx,
          stage: STAGE_ORDER[1],
          cycle: this.currentCycle,
          isStalled: true,
          isBubble: false
        };
        // Don't update activeInstructions - stays in ID
        
        // Insert bubble in EX stage
        cycleRow[2] = {
          instruction: { type: 'ADD', rawText: 'BUBBLE', line: -1, dest: undefined, src1: undefined, src2: undefined } as Instruction,
          instructionIndex: -1,
          stage: STAGE_ORDER[2],
          cycle: this.currentCycle,
          isStalled: false,
          isBubble: true
        };
      } else if (stageIdx === 0 && stallIDStage) {
        // DATA-LOCK: Stall IF stage too, keep instruction in IF
        cycleRow[0] = {
          instruction: instr,
          instructionIndex: instrIdx,
          stage: STAGE_ORDER[0],
          cycle: this.currentCycle,
          isStalled: true,
          isBubble: false
        };
        // Don't update activeInstructions - stays in IF
      } else {
        // Normal progression: Move to next stage
        const nextStage = stageIdx + 1;
        this.activeInstructions.set(instrIdx, nextStage);
        
        cycleRow[nextStage] = {
          instruction: instr,
          instructionIndex: instrIdx,
          stage: STAGE_ORDER[nextStage],
          cycle: this.currentCycle,
          isStalled: false,
          isBubble: false
        };
      }
    }

    // Try to fetch new instruction (only if IF stage is not stalled)
    if (!stallIDStage && this.instructionPointer < this.instructions.length) {
      const instr = this.instructions[this.instructionPointer];
      cycleRow[0] = {
        instruction: instr,
        instructionIndex: this.instructionPointer,
        stage: 'IF',
        cycle: this.currentCycle,
        isStalled: false,
        isBubble: false
      };
      
      this.activeInstructions.set(this.instructionPointer, 0);
      this.instructionPointer++;
    }

    this.pipelineGrid.push(cycleRow);
    this.currentCycle++;

    // Continue if there are active instructions or more to fetch
    return this.activeInstructions.size > 0 || this.instructionPointer < this.instructions.length;
  }

  // Run entire pipeline simulation
  runComplete(): void {
    console.log("Pipeline: Starting simulation");
    let cycles = 0;
    while (this.stepCycle()) {
      cycles++;
      if (cycles > 1000) {
        console.error("Pipeline: Too many cycles, breaking");
        break;
      }
    }
    console.log("Pipeline: Completed in", cycles, "cycles");
    console.log("Pipeline: Grid size:", this.pipelineGrid.length);
    console.log("Pipeline: Hazards:", this.hazards.length);
  }

  getPipelineState(): PipelineState {
    return {
      cycles: this.pipelineGrid,
      currentCycle: this.currentCycle,
      hazards: this.hazards
    };
  }

  getGrid(): (PipelineEntry | null)[][] {
    return this.pipelineGrid;
  }

  getHazards(): RAWHazard[] {
    return this.hazards;
  }

  getCurrentCycle(): number {
    return this.currentCycle;
  }
}

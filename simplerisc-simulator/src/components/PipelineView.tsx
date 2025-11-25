import type { PipelineState } from '../types/pipeline';
import { STAGE_ORDER, STAGE_NAMES } from '../types/pipeline';

interface PipelineViewProps {
  pipelineState: PipelineState;
}

export function PipelineView({ pipelineState }: PipelineViewProps) {
  const { cycles, hazards } = pipelineState;

  if (cycles.length === 0) {
    return (
      <div className="bg-black rounded-lg p-4 border border-green-500">
        <h2 className="text-xl font-semibold mb-4 text-green-400">Pipeline Visualization</h2>
        <div className="text-green-700 text-center py-8">
          No pipeline data yet. Run the simulation to see pipeline stages.
        </div>
      </div>
    );
  }

  return (
    <div className="bg-black rounded-lg p-4 border border-green-500">
      <h2 className="text-xl font-semibold mb-4 text-green-400">5-Stage Pipeline</h2>
      
      {/* Hazard Summary */}
      {hazards.length > 0 && (
        <div className="mb-4 p-3 bg-red-900 bg-opacity-20 border border-red-500 rounded">
          <div className="text-red-400 font-semibold mb-2">RAW Hazards Detected: {hazards.length}</div>
          <div className="space-y-1 text-xs">
            {hazards.map((h, idx) => (
              <div key={idx} className={h.resolved ? 'text-green-600' : 'text-red-400'}>
                Cycle {h.detectedAtCycle}: I{h.producerIndex} → I{h.consumerIndex} (Register: {h.register.toUpperCase()})
                {h.resolved && ' ✓ Resolved'}
              </div>
            ))}
          </div>
        </div>
      )}

      {/* Pipeline Grid */}
      <div className="overflow-x-auto">
        <table className="w-full border-collapse text-xs font-mono">
          <thead>
            <tr className="border-b border-green-500">
              <th className="text-left p-2 text-green-400 sticky left-0 bg-black">Stage</th>
              {cycles.map((_, cycleIdx) => (
                <th key={cycleIdx} className="p-2 text-green-400 min-w-[80px]">
                  C{cycleIdx}
                </th>
              ))}
            </tr>
          </thead>
          <tbody>
            {STAGE_ORDER.map((stage, stageIdx) => (
              <tr key={stage} className="border-b border-green-700">
                <td className="p-2 text-green-400 font-semibold sticky left-0 bg-black border-r border-green-500">
                  {stage}
                  <div className="text-[10px] text-green-600">{STAGE_NAMES[stage]}</div>
                </td>
                {cycles.map((cycleRow, cycleIdx) => {
                  const entry = cycleRow[stageIdx];
                  
                  if (!entry) {
                    return (
                      <td key={cycleIdx} className="p-2 text-center border border-green-900">
                        <span className="text-green-900">-</span>
                      </td>
                    );
                  }

                  if (entry.isBubble) {
                    return (
                      <td key={cycleIdx} className="p-2 text-center bg-red-900 bg-opacity-20 border border-red-700">
                        <div className="text-red-400 font-bold">BUBBLE</div>
                        <div className="text-[10px] text-red-600">NOP</div>
                      </td>
                    );
                  }

                  if (entry.isStalled) {
                    return (
                      <td key={cycleIdx} className="p-2 text-center bg-yellow-900 bg-opacity-30 border border-yellow-500">
                        <div className="text-yellow-300 font-semibold">I{entry.instructionIndex}</div>
                        <div className="text-[10px] text-yellow-600 truncate" title={entry.instruction.rawText}>
                          {entry.instruction.type} (STALLED)
                        </div>
                      </td>
                    );
                  }

                  return (
                    <td key={cycleIdx} className="p-2 text-center bg-green-900 bg-opacity-20 border border-green-500">
                      <div className="text-green-300 font-semibold">I{entry.instructionIndex}</div>
                      <div className="text-[10px] text-green-600 truncate" title={entry.instruction.rawText}>
                        {entry.instruction.type}
                      </div>
                    </td>
                  );
                })}
              </tr>
            ))}
          </tbody>
        </table>
      </div>

      {/* Legend */}
      <div className="mt-4 flex gap-4 text-xs flex-wrap">
        <div className="flex items-center gap-2">
          <div className="w-4 h-4 bg-green-900 bg-opacity-20 border border-green-500"></div>
          <span className="text-green-600">Instruction</span>
        </div>
        <div className="flex items-center gap-2">
          <div className="w-4 h-4 bg-yellow-900 bg-opacity-30 border border-yellow-500"></div>
          <span className="text-green-600">Stalled (Data-Lock)</span>
        </div>
        <div className="flex items-center gap-2">
          <div className="w-4 h-4 bg-red-900 bg-opacity-20 border border-red-700"></div>
          <span className="text-green-600">Bubble (NOP)</span>
        </div>
        <div className="flex items-center gap-2">
          <div className="w-4 h-4 border border-green-900"></div>
          <span className="text-green-600">Empty</span>
        </div>
      </div>

      {/* Stats */}
      <div className="mt-4 grid grid-cols-3 gap-4 text-sm">
        <div className="p-2 bg-black border border-green-700 rounded">
          <div className="text-green-600">Total Cycles</div>
          <div className="text-green-400 font-bold text-lg">{cycles.length}</div>
        </div>
        <div className="p-2 bg-black border border-green-700 rounded">
          <div className="text-green-600">RAW Hazards</div>
          <div className="text-red-400 font-bold text-lg">{hazards.length}</div>
        </div>
        <div className="p-2 bg-black border border-green-700 rounded">
          <div className="text-green-600">Bubbles Inserted</div>
          <div className="text-yellow-400 font-bold text-lg">
            {cycles.flat().filter(e => e?.isBubble).length}
          </div>
        </div>
      </div>
    </div>
  );
}

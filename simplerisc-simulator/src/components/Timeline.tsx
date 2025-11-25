import type { ExecutionStep } from '../types';

interface TimelineProps {
  history: ExecutionStep[];
  maxItems?: number;
}

export function Timeline({ history, maxItems = 10 }: TimelineProps) {
  const recentHistory = history.slice(-maxItems);

  return (
    <div className="bg-black rounded-lg p-4 border border-green-500">
      <h2 className="text-xl font-semibold mb-4 text-green-400">Execution History</h2>
      <div className="space-y-2 max-h-96 overflow-y-auto">
        {recentHistory.length === 0 ? (
          <div className="text-green-700 text-center py-8">
            No execution history yet. Click Step or Run to begin.
          </div>
        ) : (
          recentHistory.map((step, idx) => (
            <div
              key={idx}
              className="bg-black p-3 rounded border border-green-700 hover:border-green-400 transition-colors"
            >
              <div className="flex items-center justify-between mb-2">
                <span className="text-xs text-green-600">Cycle {step.cycle}</span>
                <span className="text-xs font-mono bg-green-900 text-green-300 px-2 py-1 rounded border border-green-700">
                  {step.stage}
                </span>
              </div>
              <div className="font-mono text-sm text-green-400 mb-2">
                {step.instruction.rawText}
              </div>
              <div className="text-xs text-green-600">
                {step.description}
              </div>
              {Object.keys(step.registerChanges).length > 0 && (
                <div className="mt-2 flex flex-wrap gap-2">
                  {Object.entries(step.registerChanges).map(([reg, value]) => (
                    <span
                      key={reg}
                      className="text-xs bg-green-900 text-green-300 px-2 py-1 rounded font-mono border border-green-700"
                    >
                      {reg.toUpperCase()}: {typeof value === 'number' ? `0x${value.toString(16).toUpperCase()}` : 'N/A'}
                    </span>
                  ))}
                </div>
              )}
            </div>
          ))
        )}
      </div>
    </div>
  );
}

import type { Instruction } from '../types';

interface CodeEditorProps {
  code: string;
  onChange: (code: string) => void;
  currentLine: number;
  instructions: Instruction[];
}

export function CodeEditor({ code, onChange, currentLine, instructions }: CodeEditorProps) {
  const lines = code.split('\n');

  return (
    <div className="bg-black rounded border border-green-500 overflow-hidden">
      <div className="flex">
        {/* Line numbers with pointer */}
        <div className="bg-black px-3 py-4 text-right select-none border-r border-green-500">
          {lines.map((_, idx) => {
            const isCurrentLine = instructions[currentLine]?.line === idx;
            return (
              <div
                key={idx}
                className={`font-mono text-sm leading-6 flex items-center justify-end gap-2 ${
                  isCurrentLine
                    ? 'text-green-400 font-bold'
                    : 'text-green-700'
                }`}
              >
                {isCurrentLine && <span className="text-green-400">→</span>}
                <span className="w-8">{idx + 1}</span>
              </div>
            );
          })}
        </div>

        {/* Code area */}
        <div className="flex-1 relative">
          {/* Highlighted current line background - subtle highlight */}
          {instructions[currentLine] && (
            <div
              className="absolute left-0 right-0 bg-green-900 bg-opacity-30 pointer-events-none border-l-2 border-green-400"
              style={{
                top: `${instructions[currentLine].line * 24}px`,
                height: '24px',
              }}
            />
          )}

          <textarea
            value={code}
            onChange={(e) => onChange(e.target.value)}
            className="w-full h-[600px] bg-transparent text-green-400 font-mono p-4 resize-none focus:outline-none leading-6 relative z-10"
            spellCheck={false}
            style={{ caretColor: '#22c55e' }}
          />
        </div>
      </div>
    </div>
  );
}

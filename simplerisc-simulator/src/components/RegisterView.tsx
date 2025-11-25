import { useEffect, useState } from 'react';
import type { Registers } from '../types';

interface RegisterViewProps {
  registers: Registers;
  changedRegisters?: Set<string>;
}

export function RegisterView({ registers, changedRegisters = new Set() }: RegisterViewProps) {
  const [flashingRegs, setFlashingRegs] = useState<Set<string>>(new Set());

  useEffect(() => {
    if (changedRegisters.size > 0) {
      setFlashingRegs(changedRegisters);
      const timer = setTimeout(() => setFlashingRegs(new Set()), 500);
      return () => clearTimeout(timer);
    }
  }, [changedRegisters]);

  const renderRegister = (name: string, value: number) => {
    const isChanged = flashingRegs.has(name);
    
    return (
      <div
        key={name}
        className={`bg-black p-3 rounded border transition-all duration-300 ${
          isChanged
            ? 'border-green-400 bg-green-500 bg-opacity-20 shadow-lg shadow-green-500/50'
            : 'border-green-700'
        }`}
      >
        <div className="flex justify-between items-center">
          <span className="text-green-400 font-mono font-semibold">
            {name.toUpperCase()}
          </span>
          <div className="text-right">
            <div className={`font-mono transition-colors ${
              isChanged ? 'text-green-300 font-bold' : 'text-green-400'
            }`}>
              0x{value.toString(16).padStart(8, '0').toUpperCase()}
            </div>
            <div className="font-mono text-xs text-green-600">
              ({value})
            </div>
          </div>
        </div>
      </div>
    );
  };

  return (
    <div className="bg-black rounded-lg p-4 border border-green-500">
      <h2 className="text-xl font-semibold mb-4 text-green-400">Registers</h2>
      <div className="grid grid-cols-2 gap-2">
        {/* Regular registers */}
        {(Object.keys(registers) as (keyof Registers)[])
          .filter(key => key !== 'flags')
          .map(key => renderRegister(key, registers[key] as number))}
        
        {/* FLAGS register */}
        <div className="col-span-2 bg-black p-3 rounded border border-green-700">
          <div className="font-mono text-sm">
            <span className="text-green-400 font-semibold">FLAGS:</span>
            <span className={`ml-3 ${registers.flags.E ? 'text-green-400 font-bold' : 'text-green-800'}`}>
              E={registers.flags.E}
            </span>
            <span className={`ml-3 ${registers.flags.GT ? 'text-green-400 font-bold' : 'text-green-800'}`}>
              GT={registers.flags.GT}
            </span>
          </div>
        </div>
      </div>
    </div>
  );
}

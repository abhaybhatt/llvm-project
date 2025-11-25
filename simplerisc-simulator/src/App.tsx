import { useState } from 'react';
import { SimpleRiscVM } from './core/vm';
import { PipelineSimulator } from './core/pipeline';
import { examples } from './examples';
import { CodeEditor } from './components/CodeEditor';
import { RegisterView } from './components/RegisterView';
import { PipelineView } from './components/PipelineView';
import type { Registers, ExecutionStep } from './types';
import type { PipelineState } from './types/pipeline';

function App() {
  const [vm] = useState(() => new SimpleRiscVM());
  const [pipeline] = useState(() => new PipelineSimulator());
  const [code, setCode] = useState(examples[0].code);
  const [registers, setRegisters] = useState<Registers>(vm.getRegisters());
  const [currentLine, setCurrentLine] = useState(0);
  const [status, setStatus] = useState<string>('idle');
  const [history, setHistory] = useState<ExecutionStep[]>([]);
  const [changedRegisters, setChangedRegisters] = useState<Set<string>>(new Set());
  const [currentExample, setCurrentExample] = useState<typeof examples[0] | null>(null);
  const [pipelineState, setPipelineState] = useState<PipelineState>({ cycles: [], currentCycle: 0, hazards: [] });

  const loadExample = (exampleName: string) => {
    const example = examples.find(ex => ex.name === exampleName);
    if (example) {
      console.log("Loading example:", exampleName);
      setCurrentExample(example);
      setCode(example.code);
      vm.loadAssembly(example.code); // This calls reset() internally
      
      // Set initial registers AFTER loading (which resets them)
      if (example.initialRegisters) {
        console.log("Setting initial registers:", example.initialRegisters);
        Object.entries(example.initialRegisters).forEach(([reg, val]) => {
          console.log(`Setting ${reg} = ${val}`);
          vm.setRegister(reg as any, val);
        });
      }
      
      updateState();
      console.log("Registers after load:", vm.getRegisters());
    }
  };

  const updateState = () => {
    setRegisters(vm.getRegisters());
    setCurrentLine(vm.getCurrentLine());
    setStatus(vm.getStatus());
    setHistory(vm.getHistory());
    setChangedRegisters(vm.getChangedRegisters());
  };

  const handleStep = () => {
    console.log("step");
    vm.step();
    updateState();
  };

  const handleRun = () => {
    vm.run();
    updateState();
  };

  const handleReset = () => {
    console.log("handleReset called");
    vm.loadAssembly(code);
    
    // If we have a current example with initial registers, restore them
    if (currentExample?.initialRegisters) {
      console.log("Restoring initial registers:", currentExample.initialRegisters);
      Object.entries(currentExample.initialRegisters).forEach(([reg, val]) => {
        vm.setRegister(reg as any, val);
      });
    }
    
    updateState();
  };

  const handleLoad = () => {
    console.log("handleLoad called");
    vm.loadAssembly(code);
    
    // If we have a current example with initial registers, restore them
    if (currentExample?.initialRegisters) {
      console.log("Restoring initial registers:", currentExample.initialRegisters);
      Object.entries(currentExample.initialRegisters).forEach(([reg, val]) => {
        vm.setRegister(reg as any, val);
      });
    }
    
    // Load instructions into pipeline simulator
    pipeline.loadInstructions(vm.getInstructions());
    setPipelineState(pipeline.getPipelineState());
    
    updateState();
  };

  const handleRunPipeline = () => {
    console.log("Running pipeline simulation");
    const instructions = vm.getInstructions();
    console.log("Instructions to simulate:", instructions);
    
    pipeline.loadInstructions(instructions);
    pipeline.runComplete();
    
    const state = pipeline.getPipelineState();
    console.log("Pipeline state:", state);
    console.log("Cycles:", state.cycles.length);
    console.log("Hazards:", state.hazards.length);
    
    setPipelineState(state);
  };

  return (
    <div className="min-h-screen bg-black text-green-400">
      {/* Header */}
      <header className="bg-black border-b-2 border-green-500 p-4">
        <div className="container mx-auto flex items-center justify-between">
          <h1 className="text-2xl font-bold text-green-400">
            SimpleRisc Simulator
          </h1>
          <div className="flex gap-2">
            <select 
              onChange={(e) => loadExample(e.target.value)}
              className="bg-black text-green-400 px-4 py-2 rounded border border-green-500 focus:outline-none focus:border-green-300"
            >
              <option value="">Select Example...</option>
              {examples.map(ex => (
                <option key={ex.name} value={ex.name}>{ex.name}</option>
              ))}
            </select>
          </div>
        </div>
      </header>

      {/* Main Content */}
      <div className="container mx-auto p-4">
        <div className="grid grid-cols-1 xl:grid-cols-3 gap-4">
          
          {/* Left Panel: Code Editor */}
          <div className="xl:col-span-2 space-y-4">
            <div className="bg-black rounded-lg p-4 border border-green-500">
              <h2 className="text-xl font-semibold mb-4 text-green-400">Assembly Code</h2>
              <CodeEditor
                code={code}
                onChange={setCode}
                currentLine={currentLine}
                instructions={vm.getInstructions()}
              />
              <div className="flex gap-2 mt-4">
                <button 
                  onClick={handleLoad}
                  className="bg-green-700 hover:bg-green-600 text-green-100 px-4 py-2 rounded font-semibold transition-colors border border-green-500"
                >
                  Load
                </button>
                <button 
                  onClick={handleStep}
                  disabled={status === 'finished'}
                  className="bg-green-700 hover:bg-green-600 text-green-100 px-4 py-2 rounded font-semibold disabled:opacity-30 transition-colors border border-green-500"
                >
                  Step
                </button>
                <button 
                  onClick={handleRun}
                  disabled={status === 'finished'}
                  className="bg-green-700 hover:bg-green-600 text-green-100 px-4 py-2 rounded font-semibold disabled:opacity-30 transition-colors border border-green-500"
                >
                  Run
                </button>
                <button 
                  onClick={handleReset}
                  className="bg-green-700 hover:bg-green-600 text-green-100 px-4 py-2 rounded font-semibold transition-colors border border-green-500"
                >
                  Reset
                </button>
                <button 
                  onClick={handleRunPipeline}
                  className="bg-blue-700 hover:bg-blue-600 text-blue-100 px-4 py-2 rounded font-semibold transition-colors border border-blue-500"
                >
                  🔄 Run Pipeline
                </button>
              </div>
              <div className="mt-4 flex items-center gap-6 text-sm">
                <div>
                  <span className="text-green-600">Status: </span>
                  <span className={`font-semibold ${
                    status === 'finished' ? 'text-green-400' : 
                    status === 'running' ? 'text-green-300' : 'text-green-500'
                  }`}>
                    {status.toUpperCase()}
                  </span>
                </div>
                <div>
                  <span className="text-green-600">Line: </span>
                  <span className="font-semibold text-green-400">{currentLine}</span>
                </div>
                <div>
                  <span className="text-green-600">Cycle: </span>
                  <span className="font-semibold text-green-400">{history.length}</span>
                </div>
              </div>
            </div>

            {/* Pipeline Visualization */}
            <PipelineView pipelineState={pipelineState} />
          </div>

          {/* Right Panel: Registers */}
          <div>
            <RegisterView registers={registers} changedRegisters={changedRegisters} />
          </div>
        </div>
      </div>
    </div>
  );
}

export default App;

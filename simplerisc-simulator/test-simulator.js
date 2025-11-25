// Quick test of the simulator core
import { SimpleRiscVM } from './src/core/vm.js';

const vm = new SimpleRiscVM();

// Test Fibonacci
const fibCode = `
add r0, r0, r1
add r1, r1, r0
add r0, r0, r1
ret
`;

console.log('Testing SimpleRisc Simulator...\n');

vm.loadAssembly(fibCode);
vm.setRegister('r0', 1);
vm.setRegister('r1', 1);

console.log('Initial state:');
console.log('R0:', vm.getRegister('r0'));
console.log('R1:', vm.getRegister('r1'));

console.log('\nExecuting...');
while (vm.step()) {
  console.log(`Line ${vm.getCurrentLine()}: R0=${vm.getRegister('r0')}, R1=${vm.getRegister('r1')}`);
}

console.log('\nFinal state:');
console.log('R0:', vm.getRegister('r0'));
console.log('R1:', vm.getRegister('r1'));
console.log('Status:', vm.getStatus());

console.log('\n✅ Test completed\!');

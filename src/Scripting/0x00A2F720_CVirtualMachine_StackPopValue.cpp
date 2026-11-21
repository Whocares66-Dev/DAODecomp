class CVirtualMachineStack {
public:
 int unk0, unk4, unk8;
 int* tags;
 int* values;
 int unk14;
 __declspec(noinline) int GetDword_0x0();
 void Truncate(int count);
};
int CVirtualMachineStack::GetDword_0x0() { return unk0; }
class ScriptStackValue {
public:
 ScriptStackValue(int tag, void* source, CVirtualMachineStack* ownerStack);
};
class CVirtualMachine {
public:
 char pad0[0x1738];
 CVirtualMachineStack stack;
 int StackPopValue(ScriptStackValue* value);
};
// FUNCTION: 0x00A2F720
int CVirtualMachine::StackPopValue(ScriptStackValue* value) {
 int count = stack.GetDword_0x0();
 if (count <= 0) { return 0; } else {
  --count;
  value->ScriptStackValue::ScriptStackValue(stack.tags[count], &stack.values[count], &stack);
  stack.Truncate(count);
  return 1;
 }
}



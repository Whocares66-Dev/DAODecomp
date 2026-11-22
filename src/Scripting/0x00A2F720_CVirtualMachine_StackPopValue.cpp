#include "ScriptStackValue.h"  // verified class header (tools/adopt.py)

struct VMStackStorage : CVirtualMachineStack {
 int sp, unk4, unk8;
 int* tags;
 int* values;
 int unk14;
 __declspec(noinline) int GetDword_0x0();
 void FUN_00A2F390(int count);
};

int VMStackStorage::GetDword_0x0() { return sp; }

#pragma comment(linker, "/alternatename:?FUN_00A2F390@VMStackStorage@@QAEXH@Z=?Truncate@CVirtualMachineStack@@QAEXH@Z")

// The executable names Init as a constructor. Use its original entry point
// with the verified member signature and link it to the consolidated method.
struct StackValueEntry {
 void FUN_00A2DB10(int tag, void* source, CVirtualMachineStack* owner);
};
#pragma comment(linker, "/alternatename:?FUN_00A2DB10@StackValueEntry@@QAEXHPAXPAVCVirtualMachineStack@@@Z=?Init@ScriptStackValue@@QAEXHPAXPAVCVirtualMachineStack@@@Z")

class CVirtualMachine {
public:
 char pad0[0x1738];
 VMStackStorage stack;
 int StackPopValue(ScriptStackValue* value);
};
// FUNCTION: 0x00A2F720
int CVirtualMachine::StackPopValue(ScriptStackValue* value) {
 int count = stack.GetDword_0x0();
 if (count <= 0) { return 0; } else {
  --count;
  typedef void (ScriptStackValue::*InitMethod)(int, void*, CVirtualMachineStack*);
  (value->*reinterpret_cast<InitMethod>(&StackValueEntry::FUN_00A2DB10))(stack.tags[count], &stack.values[count], &stack);
  stack.FUN_00A2F390(count);
  return 1;
 }
}



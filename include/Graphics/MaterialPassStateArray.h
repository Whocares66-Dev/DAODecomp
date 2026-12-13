#pragma once
#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{
class MaterialPass;
class MaterialState;

// MaterialPassStateArray::PassBinding (the library's name, addr-lib 32a5e03):
// one pass's binding in a MaterialPassStateArray
// (MaterialStateOverride::passBindings): 0xC bytes, no virtual functions. The
// constructor 0x004F4BC0 stores 0 at +0 and builds a
// Multithreading::SynchSafePointer at +4 from null (0x00534A70); the
// destructor 0x004F3330 is `add ecx, 4; jmp 0x00538F30` (that pointer's
// Release), so it is the implicit one. The address library files the two under
// different owners (Graphics::MaterialStateOverride::PassBinding::PassBinding
// and Graphics::MaterialOpacity::PassBinding::~PassBinding); they are one
// class, held by MaterialPassStateArray::data. `states` is the pass's state
// block (MaterialPass::GetStateBlockRef), cloned into by MaterialState::Clone.

class MaterialPassStateArray
{
  public:
    class PassBinding
    {
      public:
        PassBinding() : pass(0), states(0)
        {
        } // 0x004F4BC0, plain ret
        ~PassBinding()
        {
        } // 0x004F3330, plain ret
        MaterialPass *pass;                                     // +0x0
        Multithreading::SynchSafePointer<MaterialState> states; // +0x4
    };
    MaterialPassStateArray(unsigned int count);
    ~MaterialPassStateArray(); // 0x004F3780
    void Clear();
    PassBinding *GetData(); // 0x004621C0: folded `mov eax,[ecx]` getter (reads data)
    void Resize(unsigned int count);
    PassBinding *data;
    unsigned int count;
};
} // namespace Graphics

#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
namespace Graphics { class GraphicsDriver; }

namespace Graphics
{
class MemoryFootprintTally;
class MaterialTechnique;

// A node of a material semantic's technique tree, built by
// MaterialLogicTemp::Build 0x0050AE10 (constructor 0x00507650, 0x20 bytes):
// SelectTechnique returns the first technique, its own or a child's, whose
// tests and passes validate.
class MaterialLogicBlock : public IMemoryFootprint
{
  public:
    virtual ~MaterialLogicBlock();                 // 0x00507570
    virtual void GetMemoryFootprint(int *, int *); // 0x00507450
    void SetTechnique(MaterialTechnique *);                     // 0x00507260
    unsigned char TestsPass(Graphics::GraphicsDriver *);               // 0x00507280
    bool IsValid();                                // folded with 0x00507270
    bool Validate();                               // 0x00507330
    MaterialTechnique *SelectTechnique(Graphics::GraphicsDriver *);    // 0x005073C0
    void VisitShaders(MemoryFootprintTally *tally);                    // 0x00507500
    MaterialLogicBlock();                          // 0x00507650
    void AddChild(MaterialLogicBlock *child);      // 0x005076C0 (the library's signature: void* child)
    // Build calls these two; each is one of the folded tiny bodies: SetName does
    // nothing (folded no-op (ret 4) 0x00455850), SetTestFlags stores +0x1C
    // (folded set dword 0x1C 0x0081CDD0)
    void SetName(const ECBase::ECString &name);
    void SetTestFlags(unsigned int flags);

    ECBase::ECDynArray<MaterialLogicBlock *> children; // +0x04
    MaterialTechnique *technique14;                    // +0x14
    bool flag18;                                       // +0x18
    int unk1C;                                         // +0x1C, the test flags
};
} // namespace Graphics

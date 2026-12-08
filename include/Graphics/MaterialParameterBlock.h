#pragma once
// Graphics::MaterialParameterBlock: one material pass's constant-register block
// of a MaterialObjectInstance; 0x18 bytes
// (MaterialObjectInstance::PreparePassBlock 0x004F4250: push 0x18, operator new
// 0x00413660, ECDynArray constructor 0x00457690 on the block, then +0x10 = -1;
// the instance's pass-block array holds pointers to them).
#include "ECBase/ECDynArray.h"
#include <stddef.h>

namespace Graphics
{
class GraphicsDriver;
class MaterialPass;
class MaterialParam;

class MaterialParameterBlock
{
  public:
    // One register range of a stage: AddRange 0x00504DD0 stores them in this
    // order.
    struct Range
    {
        bool vertexStage;
        bool floatFlag;
        unsigned char pad2;
        unsigned char pad3;
        unsigned int slotOffset;
        unsigned int startRegister;
        unsigned int count;
    };

    // inline in MaterialObjectInstance::PreparePassBlock 0x004F42B2: the
    // ECDynArray constructor, +0x10 = -1, +0x14 = 0
    MaterialParameterBlock() : ranges(0)
    {
        parameterOffset = -1;
        owner = 0;
    }
    void AddRange(unsigned int slotOffset, unsigned int startRegister, unsigned int count, unsigned char floatFlag,
                  unsigned char vertexStage);          // 0x00504DD0
    void Allocate(unsigned int registers);             // 0x00505F00: parameterOffset =
                                                       // MaterialPass::AllocParameterBytes(registers
                                                       // << 4)
    void Reset();                                      // 0x00504E10: parameterOffset = -1, ranges cleared, owner = 0
    void UploadConstantRanges(GraphicsDriver *device); // 0x00504470
    void WriteFloatParameter(MaterialParam *param, const void *src);  // 0x0050FBC0
    void WriteParameter(MaterialParam *param, const void *src, unsigned int bytes); // 0x0050FB30
    void WriteVector4Parameter(MaterialParam *param, const void *data);       // 0x0050FEB0

    ECBase::ECDynArray<Range> ranges; // +0x0 (0x10 bytes)
    int parameterOffset;              // +0x10: byte offset in the shared parameter pool (-1
                                      // when none)
    MaterialPass *owner;              // +0x14: the pass this block was set up for
                                      // (MaterialPass::InitParameterBlock)
};
} // namespace Graphics
typedef char MaterialParameterBlock_size[sizeof(Graphics::MaterialParameterBlock) == 0x18 ? 1 : -1];
typedef char MaterialParameterBlock_o10[offsetof(Graphics::MaterialParameterBlock, parameterOffset) == 0x10 ? 1 : -1];
typedef char MaterialParameterBlock_o14[offsetof(Graphics::MaterialParameterBlock, owner) == 0x14 ? 1 : -1];

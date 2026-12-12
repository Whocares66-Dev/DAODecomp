#pragma once
// EC::Cutscene::Actor::ActionFrameBufferEffect: a cutscene action that adds a
// screen frame-buffer effect for its span. Base Actor::Action (RTTI). sizeof
// 0x54: the allocation before its constructor 0x007DBB60 is `push 0x54`
// (exe_class.py alloc sizes {84: 1}).
// vftable 0x00B23290 (9 slots, through RTTI): 0 scalar deleting destructor
// 0x007DC0B0, 1 Update 0x007D4500, 2 Reset 0x007D4800 (its own); 3..8 are
// Action's (Stub::NoOp 0x005BDCF0, NoOp_4 0x00455850, ReturnFalse 0x005C5E80).
// Members: the constructor 0x007DBB60 zeroes +0x28 and +0x30 (0x007DBBCA,
// 0x007DBBCD) and constructs the vectors at +0x34 (0x006827E0) and +0x44
// (0x007D77A0), which end at 0x54. +0x2C is read by Update/Reset as a pointer
// to the time resource (the matched definitions); the destructor 0x007D96D0
// removes +0x28 from the screen effect list and deletes it.
#include "EC/Cutscene/Actor/Action.h"
#include "ECBase/ECDynArray.h"

namespace Renderer
{
class FrameBufferEffect;
class FrameBufferResource;
class FBFloat32Resource;
class FBVector4fResource;
} // namespace Renderer

namespace EC
{
namespace Cutscene
{
class Actor::ActionFrameBufferEffect : public Actor::Action
{
  public:
    ActionFrameBufferEffect(Gff4::StructReader *reader,
                            Actor *actor);       // 0x007DBB60
    virtual ~ActionFrameBufferEffect();          // slot 0, 0x007DC0B0 (scalar deleting),
                                                 // body 0x007D96D0
    virtual void Update(float dt, float tLocal); // slot 1, 0x007D4500
    virtual void Reset();                        // slot 2, 0x007D4800

    struct Key
    {
        Renderer::FBFloat32Resource *res;
        float def;
        signed char curve;
    };

    // WStringMap<ParameterValue> copies the 0x18-byte default to +0x28
    // (0x007D99B0). Update walks the array with the same stride (0x007D4500).
    // ECDynArray<ParameterValue>::s_default is at 0x00C38ED4.
    // Update skips -1 and uses the curve index as the destination component.
    struct ParameterValue
    {
        Renderer::FBVector4fResource *target; // +0x00
        float v[4];                           // +0x04
        signed char curve[4];                 // +0x14
    };

    Renderer::FrameBufferEffect *effect;           // +0x28: owned
    Renderer::FrameBufferResource *timeResource;   // +0x2C
    unsigned char addedToScreenList;               // +0x30: cleared in the constructor
    char pad31[3];                                 // +0x31
    ECBase::ECDynArray<Key> keys;                  // +0x34: constructor 0x006827E0
    ECBase::ECDynArray<ParameterValue> parameters; // +0x44: constructor 0x007D77A0
};
} // namespace Cutscene
} // namespace EC

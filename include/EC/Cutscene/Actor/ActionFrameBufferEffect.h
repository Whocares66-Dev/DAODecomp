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
#include <vector>
#include <map>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>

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
    static Key s_emptyKey;

    // One effect parameter's value, 0x18 bytes
    // (ActionFrameBufferEffect::s_emptyParameter 0x00C38ED4's size; the vector at
    // +0x44 is walked with a 24-byte stride in Update 0x007D4500; ParameterSet's
    // constructor 0x007D99B0 copies six dwords into its +0x28). Members from
    // Update: the target object (a 4-float value is stored at target+0x2C), four
    // floats, four signed curve indices (-1 = none; otherwise v[c] = EvalCurve(c,
    // t)).
    struct ParameterValue
    {
        Renderer::FBVector4fResource *target; // +0x00
        float v[4];                           // +0x04
        signed char curve[4];                 // +0x14
    };
    static ParameterValue s_emptyParameter;

    // The parameters by name plus one name and value (constructor 0x007D99B0,
    // destructor 0x007D9A80, size 0x40: std::map head at +4 made by _Buynode
    // 0x007CFF10, the name's constructor 0x004C0D90 at +0x0C, six dwords stored
    // at +0x28..+0x3C from the by-value ParameterValue argument at
    // esp+0x44..0x58).
    class ParameterSet
    {
      public:
        ParameterSet(ParameterValue value);                    // 0x007D99B0
        ~ParameterSet();                                       // 0x007D9A80
        std::map<ECBase::ECString, ParameterValue> parameters; // +0x00 (0xC bytes in VC8)
        ECBase::ECString name;                                 // +0x0C (0x1C bytes)
        ParameterValue value;                                  // +0x28
    };

    Renderer::FrameBufferEffect *effect;           // +0x28: zeroed in the constructor; deleted by the destructor
    Renderer::FrameBufferResource *timeResource;   // +0x2C
    unsigned char addedToScreenList;               // +0x30: cleared in the constructor
    char pad31[3];                                 // +0x31
    ECBase::ECDynArray<Key> keys;                  // +0x34: constructor 0x006827E0
    ECBase::ECDynArray<ParameterValue> parameters; // +0x44: ECDynArray<ParameterValue>(unsigned int) 0x007D77A0
                                                   // (the library's name)
};
} // namespace Cutscene
} // namespace EC
typedef char
    EC__Cutscene__ActionFrameBufferEffect_size[sizeof(EC::Cutscene::Actor::ActionFrameBufferEffect) == 0x54 ? 1 : -1];
typedef char EC__Cutscene__ActionFrameBufferEffect_off
    [offsetof(EC::Cutscene::Actor::ActionFrameBufferEffect, parameters) == 0x44 ? 1 : -1];
typedef char EC__Cutscene__ActionFrameBufferEffect_Key_size
    [sizeof(EC::Cutscene::Actor::ActionFrameBufferEffect::Key) == 0xC ? 1 : -1];
typedef char EC__Cutscene__ActionFrameBufferEffect_ParameterValue_size
    [sizeof(EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue) == 0x18 ? 1 : -1];
typedef char EC__Cutscene__ActionFrameBufferEffect_ParameterSet_size
    [sizeof(EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterSet) == 0x40 ? 1 : -1];

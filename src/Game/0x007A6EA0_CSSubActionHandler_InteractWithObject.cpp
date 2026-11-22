// Interacts with the controller target, advances its phase, and plays paired clips.
#include "CSubActionController.h"

// Supplement the nonvirtual accessors omitted by SubAction.h.
#define GetFlag(indexDecl) GetFlag(indexDecl); \
    int GetInteger(unsigned int index); \
    int GetObject(unsigned int index); \
    void SetInteger(unsigned int index, int value)
#include "SubAction.h"
#undef GetFlag

namespace SmartData
{
class Attribute
{
  public:
    char pad0[0xc];
    int unkC;
    int Get();
};
} // namespace SmartData
class CCCreature;
class CCObject
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual CCCreature *AsCreature();
    unsigned char IsAnimationLooping(int);
    int AnimationLength(int);
    int GetPlayingAnimation();
};
class CCCreature : public CCObject
{
  public:
    SmartData::Attribute attr;
    char pad14[0x40c];
    unsigned char unk420;
    char pad421[0x853];
    int unkC74, unkC78, unkC7C;
    unsigned char unkC80;
    int AnimationStepLength(unsigned int);
    void SetControllerInteractionCount(unsigned char);
};
class CClientExoApp
{
  public:
    CCObject *GetObjectById(unsigned int);
};
extern CClientExoApp *g_clientExoApp;
class __declspec(align(16)) DeathblowParams
{
  public:
    DeathblowParams();
    unsigned int object;
    bool flag;
    unsigned char pad5, pad6, pad7;
    int type;
    int action;
    int pad10[12];
};
class CSSubActionHandler : public CSubActionController
{
  public:
    int InteractWithObject(SubAction *, CCObject *);
    static int __cdecl GetInteractionAnimation(unsigned int, char, int, int, int);
    static void __cdecl PlayClipWithPlacement(CCObject *, int, bool, DeathblowParams *);
};
// The handler supplies ECX at this call site. The timer preserves EDX.
__declspec(noinline) int __stdcall SubAction::RemainingMs(SubAction *self)
{
    if (self && self->durationMs > 0)
        return self->durationMs - self->elapsedMs;
    return 0;
}
// FUNCTION: 0x007A6EA0
int CSSubActionHandler::InteractWithObject(SubAction *subAction, CCObject *owner)
{
    CDataArrays *arrays = subAction->data;
    CCCreature *creature = owner->AsCreature();
    if (creature && arrays)
    {
        CCObject *target = g_clientExoApp->GetObjectById(arrays->GetObject(0));
        if (!target)
            return -7;
        int type = 0x7b;
        if (target->AsCreature())
            type = 0x7c;
        bool side = arrays->GetFlag(2) == 1 || !target->AsCreature();
        int action = arrays->GetInteger(0);
        int variant = arrays->GetInteger(1);
        int phase = arrays->GetInteger(3);
        if (creature->unkC74 == -1)
        {
            creature->unkC78 = variant;
            creature->unkC74 = action;
            creature->unkC7C = arrays->GetInteger(2);
            creature->unkC80 = arrays->GetFlag(4) == 1;
        }
        unsigned char repeat = creature->unkC80;
        arrays->SetInteger(2, creature->unkC7C);
        arrays->SetFlag(4, repeat);
        bool changed = action != creature->unkC74;
        bool reset = changed || (phase == 1 && variant != creature->unkC78);
        bool playClip = false;
        int result = 0;
        bool started = arrays->GetFlag(0) == 1;
        if (reset || !started)
        {
            if (changed || !started)
                phase = 0;
            arrays->SetInteger(0, creature->unkC74);
            arrays->SetInteger(1, creature->unkC78);
            arrays->SetFlag(0, 1);
            creature->SetControllerInteractionCount(0);
            creature->unk420 = 1;
            playClip = true;
        }
        else
        {
            typedef int (__thiscall *RemainingMsWithContext)(CSSubActionHandler *, SubAction *);
            if (reinterpret_cast<RemainingMsWithContext>(&SubAction::RemainingMs)(this, subAction) <= 0)
            {
                if (phase == 0 && (creature->unkC7C == 0 || creature->unkC78 <= 0))
                    phase = 1;
                switch (phase)
                {
                case 0:
                    playClip = true;
                    break;
                case 1:
                    if (creature->unkC7C >= 0)
                    {
                        if (repeat)
                            playClip = true;
                        else
                            result = 1;
                    }
                    else
                        result = 2;
                    break;
                case 2:
                    result = 1;
                    break;
                default:
                    result = -3;
                    break;
                }
                ++phase;
            }
        }
        if (playClip)
        {
            arrays->SetInteger(3, phase);
            int anim = GetInteractionAnimation(type, side, phase, creature->unkC74, creature->unkC78);
            if (anim)
            {
                int length;
                if (!owner->IsAnimationLooping(anim))
                    length = ((CCCreature *)owner)->AnimationStepLength(anim);
                else
                    length = owner->AnimationLength(anim) * creature->unkC7C;
                subAction->durationMs = subAction->elapsedMs + length;
                bool playOwnerClip = true;
                playClip = false;
                bool initiator = true;
                unsigned int id = arrays->GetObject(0);
                target = g_clientExoApp->GetObjectById(id);
                if (target && target->AsCreature())
                {
                    bool needsClip = creature->GetPlayingAnimation() != anim;
                    playOwnerClip = needsClip;
                    playClip = needsClip;
                    initiator = arrays->GetFlag(2) == 1;
                }
                DeathblowParams params;
                params.action = creature->unkC74;
                params.type = type;
                if (playOwnerClip)
                {
                    params.object = id;
                    params.flag = initiator;
                    PlayClipWithPlacement(creature, anim, initiator && phase == 0, &params);
                }
                if (playClip)
                {
                    params.object = creature->attr.Get();
                    params.flag = !initiator;
                    int anim2 =
                        GetInteractionAnimation(type, !initiator, phase, creature->unkC74, creature->unkC78);
                    PlayClipWithPlacement(target, anim2, !initiator && phase == 0, &params);
                }
            }
            else
                return -3;
        }
        return result;
    }
    return -3;
}
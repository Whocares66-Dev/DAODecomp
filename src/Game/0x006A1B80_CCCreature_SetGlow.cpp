#include "SEffectsHolder.h" // verified class header (tools/adopt.py)
namespace SmartData
{
class Attribute
{
  public:
    unsigned char GetByte_0xC();
    int unk0[3];
};
} // namespace SmartData

class AnimBase
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(void *colorData, int flag);
};

class AnimBase1
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(void *p);
};

class Vector3
{
  public:
    static void *__stdcall Zero(int);
};

class CCCreature
{
  public:
    int pad0[0x70 / 4];
    int effects[1]; // SEffectsHolder base subobject at 0x70; remaining bytes are
                    // in pad1.
    int pad1[(0x4E8 - 0x74) / 4];
    SmartData::Attribute isHostile;
    void SetGlow(int param_1);
};

// FUNCTION: 0x006A1B80
void CCCreature::SetGlow(int param_1)
{
    static float s_glowColorHostile[3] = {130.0f / 255.0f, 40.0f / 255.0f, 40.0f / 255.0f};
    static float s_glowColorFriendly[3] = {120.0f / 255.0f, 100.0f / 255.0f, 50.0f / 255.0f};
    AnimBase *anim = (AnimBase *)((SEffectsHolder *)effects)->GetAnimation();
    if (anim != 0)
    {
        switch (param_1)
        {
        case 0:
            ((AnimBase1 *)anim)->vf24(Vector3::Zero(0));
            return;
        case 1:
            if (isHostile.GetByte_0xC() != 0)
                anim->vf24(&s_glowColorHostile, 0);
            else
                anim->vf24(&s_glowColorFriendly, 0);
            return;
        }
    }
}

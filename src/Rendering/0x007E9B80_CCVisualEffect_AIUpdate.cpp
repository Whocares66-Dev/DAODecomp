// Candidate for 0x007E9B80 CCVisualEffect::AIUpdate.

#include <xmmintrin.h>

class SoundEventInstance {
public:
    void Set3DPosition(void* position);
};

class AnimBase {
public:
    void* GetPosition(void* outPosition);
};

// Stand-in for the object at +0x70 (vftable with GetAnimation at slot 24).
class AnimHolder {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual AnimBase* GetAnimation();
};

class CCVisualEffect {
public:
    char pad0[0x70];
    AnimHolder animHolder;      // +0x70
    char pad1[0x120 - 0x74];
    float posX;                 // +0x120
    float posY;                 // +0x124
    float posZ;                 // +0x128
    char pad2[0x458 - 0x12C];
    SoundEventInstance* durationSound; // +0x458
    void AIUpdate(float dt);
};

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x007E9B80
void CCVisualEffect::AIUpdate(float dt)
{
    if (durationSound != 0) {
        Vec4f pos;
        pos.x = posX;
        pos.y = posY;
        pos.z = posZ;
        AnimBase* anim = animHolder.GetAnimation();
        if (anim != 0 && pos.x == 0.0f && pos.y == 0.0f) {
            Vec4f out;
            void* p = anim->GetPosition(&out);
            *(__m128*)&pos = *(__m128*)p;
        }
        durationSound->Set3DPosition(&pos);
    }
}

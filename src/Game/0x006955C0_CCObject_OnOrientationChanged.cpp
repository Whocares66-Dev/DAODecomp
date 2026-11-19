struct Vector3 {
    float x, y, z;
    static float ToAngle(const Vector3& v);
};

class AnimBase {
public:
    bool SetFacingFromDirection(void* direction, bool useElevation);
};

extern unsigned char DAT_00b59407;

class EffectsSub {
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
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class FloatAttr {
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
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetValue(float v);
};

class CCObject {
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
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void OnOrientationChanged();
    int pad0[4];
    unsigned char type;          // +0x14
    int pad1[22];                // +0x18..+0x70
    EffectsSub fx;               // +0x70
    int pad2[(0xA8 - 0x74) / 4];
    FloatAttr worldOrientationY; // +0xA8
    int pad3[(0x130 - 0xAC) / 4];
    Vector3 orientation;         // +0x130
};

// FUNCTION: 0x006955C0
void CCObject::OnOrientationChanged()
{
    AnimBase* anim = fx.GetAnimation();
    if (anim != 0) {
        anim->SetFacingFromDirection(&orientation, type == DAT_00b59407);
    }
    worldOrientationY.SetValue(Vector3::ToAngle(orientation));
}

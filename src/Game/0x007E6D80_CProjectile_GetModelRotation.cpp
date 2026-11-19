struct AnimBase {
    void GetOrientation();
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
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
    virtual AnimBase* GetAnimation(void* out);
};

class CProjectile {
public:
    char pad0[0x70];
    SEffectsHolder holder;
    void* GetModelRotation(void* out);
};

// FUNCTION: 0x007E6D80
void* CProjectile::GetModelRotation(void* out)
{
    AnimBase* a = holder.GetAnimation(out);
    a->GetOrientation();
    return out;
}

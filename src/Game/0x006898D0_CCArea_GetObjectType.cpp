class CGameObject {
public:
    virtual ~CGameObject() {}
    virtual void SetId(unsigned int id);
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
    virtual void GetItemContainer();
    virtual void vf38();
    virtual void * AsEffectsHolder();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SaveToStruct(void* saveBlock);
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual bool ReadFields(void* a1, void* a2, void* a3);
    virtual void GetDebugString(void* outString);
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    int unk04[4];
    unsigned char objectType;   // +0x14
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder() {}
    virtual void vf04();
    virtual void vf08();
    virtual void GetDefaultEffectFlags();
    virtual void UpdateEffects();
    virtual void ApplyAllEffects();
    virtual void RemoveAllEffects();
    virtual void QueueEffectAnimation();
    virtual unsigned int Get() = 0;
    virtual int GetObjectType() = 0;
};

class CResARE {
public:
    virtual ~CResARE() {}
    int pad[0x2C];
};

class CCArea : public CGameObject, public CResARE, public SEffectsHolder {
public:
    virtual int GetObjectType();
};

// FUNCTION: 0x006898D0
int CCArea::GetObjectType()
{
    return objectType;
}

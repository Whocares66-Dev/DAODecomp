namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual int vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual int vf18();
    virtual int vf1C();
    virtual int vf20();
    virtual int vf24();
    virtual int vf28();
    virtual int vf2C();
    virtual int vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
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
};

// FUNCTION: 0x00A57F70
void CGameObject::GetDebugString(void* outString) {
    if (vf1C()) {
        ((ECBase::ECString*)outString)->Assign(L"CModule");
        return;
    }
    if (vf08()) {
        ((ECBase::ECString*)outString)->Assign(L"CArea");
        return;
    }
    if (vf10()) {
        ((ECBase::ECString*)outString)->Assign(L"CCreature");
        return;
    }
    if (vf14()) {
        ((ECBase::ECString*)outString)->Assign(L"CItem");
        return;
    }
    if (vf28()) {
        ((ECBase::ECString*)outString)->Assign(L"CTrigger");
        return;
    }
    if (vf30()) {
        ((ECBase::ECString*)outString)->Assign(L"CWaypoint");
        return;
    }
    if (vf20()) {
        ((ECBase::ECString*)outString)->Assign(L"CProjectile");
        return;
    }
    if (vf24()) {
        ((ECBase::ECString*)outString)->Assign(L"CPlaceable");
        return;
    }
    if (vf0C()) {
        ((ECBase::ECString*)outString)->Assign(L"CAreaOfEffectObject");
        return;
    }
    if (vf2C()) {
        ((ECBase::ECString*)outString)->Assign(L"CCVisualEffect");
        return;
    }
    if (vf18()) {
        ((ECBase::ECString*)outString)->Assign(L"CCObject");
        return;
    }
    ((ECBase::ECString*)outString)->Assign(L"CGameObject");
}

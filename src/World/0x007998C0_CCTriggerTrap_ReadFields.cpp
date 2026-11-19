class CResGFF {
public:
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
};

class CGameObject {
public:
    virtual ~CGameObject() {}
    virtual void SetId(unsigned int id) {}
    virtual void vf08() {}
    virtual void vf0C() {}
    virtual void vf10() {}
    virtual void vf14() {}
    virtual void vf18() {}
    virtual void vf1C() {}
    virtual void vf20() {}
    virtual void vf24() {}
    virtual void vf28() {}
    virtual void vf2C() {}
    virtual void vf30() {}
    virtual void* GetItemContainer() { return 0; }
    virtual void vf38() {}
    virtual void* AsEffectsHolder() { return 0; }
    virtual void vf40() {}
    virtual void vf44() {}
    virtual void vf48() {}
    virtual void vf4C() {}
    virtual void vf50() {}
    virtual void SaveToStruct(void* saveBlock) {}
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b) { return 0; }
    virtual int ReadFields(void* a1, void* a2, void* a3) { return 1; }
    virtual void GetDebugString(void* outString) {}
    virtual void vf64() {}
};

class CCTrigger : public CGameObject {
public:
    int pad0[(0x484 - 4) / 4];
    unsigned char cursor;
    unsigned char padc[3];
    int pad1[(0x510 - 0x488) / 4];
    int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
};

class CCTriggerTrap : public CCTrigger {
public:
    int trapDetectable;
    int trapDisarmable;
    int trapDetection;
    int trapDisarm;
    virtual int ReadFields(void* a1, void* a2, void* a3);
};

// FUNCTION: 0x007998C0
int CCTriggerTrap::ReadFields(void* a1, void* a2, void* a3)
{
    CCTrigger::ReadFields((CResGFF*)a1, (unsigned int*)a2, (unsigned int)a3);
    trapDisarmable = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDisarmable", (int*)&a3, 0);
    trapDetectable = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDetectable", (int*)&a3, 0);
    trapDisarm = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDisarm", (int*)&a3, 0);
    trapDetection = ((CResGFF*)a1)->ReadFieldBYTE((unsigned int*)a2, "TrapDetection", (int*)&a3, 0);
    cursor = 0;
    this->vf64();
    return true;
}

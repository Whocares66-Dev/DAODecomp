// Candidate for 0x00A2CD40 CRules::FindRow. Check: python tools/daocheck.py <this file>

class C2DASource {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual int FindRow(unsigned int key);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
    int FindRow(unsigned int tableId, unsigned int key);
};

// FUNCTION: 0x00A2CD40
int CRules::FindRow(unsigned int tableId, unsigned int key)
{
    C2DASource* src = gdaStore->FindTable(tableId);
    if (src) {
        return src->FindRow(key);
    }
    return -1;
}

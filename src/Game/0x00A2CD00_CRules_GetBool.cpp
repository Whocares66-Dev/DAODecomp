// Candidate for 0x00A2CD00 CRules::GetBool. Check: python tools/daocheck.py <this file>

class C2DASource {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual bool GetBoolByRowId(unsigned int row, unsigned int column, unsigned char* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
    bool GetBool(int table, unsigned int row, unsigned int column, unsigned char* out);
};

// FUNCTION: 0x00A2CD00
bool CRules::GetBool(int table, unsigned int row, unsigned int column, unsigned char* out)
{
    C2DASource* src = gdaStore->FindTable(table);
    if (src) {
        return src->GetBoolByRowId(row, column, out);
    }
    return false;
}

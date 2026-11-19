// Candidate for 0x0075BCF0 Plots::IsTutorialType. Check: python tools/daocheck.py <this file>

class C2DASource
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void GetIntByRowId(int rowId, unsigned int column, int* out);
};

class GdaStore
{
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules
{
    int unk0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class Plots
{
public:
    static bool __stdcall IsTutorialType(int entryType);
};

// FUNCTION: 0x0075BCF0
bool __stdcall Plots::IsTutorialType(int entryType)
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6c);
    if (table != 0)
    {
        int* out = &result;
        table->GetIntByRowId(entryType, 0x12e4743c, out);
    }
    return result != 0;
}

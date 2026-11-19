// Candidate for 0x0075BCB0 Plots::IsCodexType.

class C2DASource
{
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual bool GetIntByRowId(int rowId, unsigned int hash, int* out);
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
    static bool __stdcall IsCodexType(int entryType);
};

// FUNCTION: 0x0075BCB0
bool __stdcall Plots::IsCodexType(int entryType)
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6c);
    if (table)
    {
        table->GetIntByRowId(entryType, 0xeb84ee4d, &result);
    }
    return result != 0;
}

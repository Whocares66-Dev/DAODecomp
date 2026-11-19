// Candidate for 0x005B6BA0 CRules::GetStringByRowId.

class C2DASource {
public:
    virtual ~C2DASource();
    virtual bool IsLoaded() = 0;
    virtual bool Load() = 0;
    virtual bool Reset() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual void vf14() = 0;
    virtual int FindColumn(unsigned int columnHash) = 0;
    virtual int FindRow(int rowId) = 0;
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out) = 0;
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class PlaceableStateTableCache;

class CRules {
public:
    virtual ~CRules();
    GdaStore* gdaStore;
    PlaceableStateTableCache* unk8;
    static bool __stdcall GetStringByRowId(int tableId, int rowId, int columnId, void* outString);
};

extern CRules* g_rules;

// FUNCTION: 0x005B6BA0
bool __stdcall CRules::GetStringByRowId(int tableId, int rowId, int columnId, void* outString)
{
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table && rowId >= 0) {
        return table->GetStringByRowId(rowId, columnId, outString);
    }
    return false;
}

// Candidate for 0x00A2CDC0 CRules::CRules.

void operator delete(void* p);

class Container12 {
public:
    int unk0;
    Container12();
};

class PlaceableStateTableCache : public Container12 {
public:
    PlaceableStateTableCache() {}
};

class GdaStore;

class CRules {
public:
    virtual ~CRules();
    GdaStore* gdaStore;
    PlaceableStateTableCache* unk8;
    CRules();
    static bool __stdcall GetStringByRowId(int tableId, int rowId, int columnId, void* outString);
};

// FUNCTION: 0x00A2CDC0
CRules::CRules()
{
    gdaStore = 0;
    unk8 = new PlaceableStateTableCache();
}

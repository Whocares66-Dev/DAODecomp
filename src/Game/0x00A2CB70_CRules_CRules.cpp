// Candidate for 0x00A2CB70 CRules::~CRules. Check: python tools/daocheck.py <this file>

class GdaStore {
public:
    ~GdaStore();
};

class PlaceableStateTableCache {
public:
    ~PlaceableStateTableCache();
};

class ECMemory {
public:
    static void operator_delete(void* p);
};

class CRules {
public:
    virtual ~CRules();
    GdaStore* gdaStore;
    PlaceableStateTableCache* unk8;
};

// FUNCTION: 0x00A2CB70
CRules::~CRules()
{
    GdaStore* store = gdaStore;
    if (store) {
        store->~GdaStore();
        ECMemory::operator_delete(store);
        gdaStore = 0;
    }
    PlaceableStateTableCache* cache = unk8;
    if (cache) {
        cache->~PlaceableStateTableCache();
        ECMemory::operator_delete(cache);
        unk8 = 0;
    }
}

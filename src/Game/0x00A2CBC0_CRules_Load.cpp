class GdaStore {
public:
    char pad0[0x34];
    GdaStore();
    void LoadEnvironmentTables();
    void Load();
};

class PlaceableStateTableCache;

class CRules {
public:
    virtual ~CRules();
    GdaStore* gdaStore;
    PlaceableStateTableCache* unk8;
    void Load();
};

// FUNCTION: 0x00A2CBC0
void CRules::Load()
{
    if (gdaStore == 0) {
        gdaStore = new GdaStore();
    }
    gdaStore->LoadEnvironmentTables();
    gdaStore->Load();
}

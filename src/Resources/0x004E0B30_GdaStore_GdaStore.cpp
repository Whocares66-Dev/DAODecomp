#include <map>

class C2DASource;

class GdaStore {
public:
    std::map<unsigned int, void*> environmentTables;  // +0x0
    int pad0C[2];
    std::map<unsigned int, void*> nameMap;            // +0x14
    int pad20[2];
    C2DASource** tableSlots;                          // +0x28
    int tableSlotCount;                               // +0x2C

    void DeleteNamedTables();
    void DeleteIndexedTables();
    ~GdaStore();
};

// FUNCTION: 0x004E0B30
GdaStore::~GdaStore()
{
    DeleteNamedTables();
    DeleteIndexedTables();
}

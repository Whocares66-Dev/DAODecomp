#include "EC/GameObjectProxy.h"  // verified class header (tools/adopt.py)
#include "Stub.h"

class WorldDatabase {
public:
    static WorldDatabase* Get();
    unsigned int AddObjectWithId(void* proxy, unsigned int askedId);
    unsigned int AddObject(unsigned int id, void* obj);
};

// FUNCTION: 0x004D6760
unsigned int WorldDatabase::AddObject(unsigned int id, void* obj)
{
    EC::GameObjectProxy* proxy = new EC::GameObjectProxy(id);
    ((Stub*)proxy)->SetDword_0xC(obj);
    return AddObjectWithId(proxy, id);
}

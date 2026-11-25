#include "WorldDatabase.h"
#include "EC/GameObjectProxy.h"  // verified class header (tools/adopt.py)
#include "Stub.h"


// FUNCTION: 0x004D6760
unsigned int WorldDatabase::AddObject(unsigned int id, void* obj)
{
    EC::GameObjectProxy* proxy = new EC::GameObjectProxy(id);
    ((Stub*)proxy)->SetDword_0xC(obj);
    return AddObjectWithId(proxy, id);
}

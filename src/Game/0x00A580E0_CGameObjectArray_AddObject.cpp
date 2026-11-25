#include "CGameObjectArray.h"
#include "WorldDatabase.h"

class GameObject {
public:
    virtual void Slot0();
    virtual void Slot1(unsigned int r);
};


// FUNCTION: 0x00A580E0
unsigned int CGameObjectArray::AddObject(unsigned int id, GameObject* obj)
{
    if (obj == 0) {
        return 0xffffffff;
    }
    unsigned int r = WorldDatabase::Get()->AddObject(id, obj);
    obj->Slot1(r);
    return r;
}

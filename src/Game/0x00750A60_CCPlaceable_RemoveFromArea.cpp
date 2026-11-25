#include "SmartData/Attribute.h"
#include "CCPlaceable.h"


namespace Core {
class Vector {
public:
    template<class T> bool VectorContains(T* value);
    template<class T> void VectorRemoveValue(T* value);
};
}

class CCArea {
public:
    char pad0[0x338];
    Core::Vector trapIds;
    void RemoveFromStaticObjectList(unsigned int id);
};


// keeps its own CCPlaceable: C2352 'CCObject::RemoveFromArea' : illegal call of non-static member function

// FUNCTION: 0x00750A60
void CCPlaceable::RemoveFromArea()
{
    CCArea* area = Area();
    if (area != 0) {
        unsigned int id = CGameObject_data.Get();
        if (area->trapIds.VectorContains(&id) == true) {
            id = CGameObject_data.Get();
            area->trapIds.VectorRemoveValue(&id);
        }
        ApplyWalkPatch(state, 1);
        area->RemoveFromStaticObjectList(CGameObject_data.Get());
    }
    CCObject::RemoveFromArea();
}

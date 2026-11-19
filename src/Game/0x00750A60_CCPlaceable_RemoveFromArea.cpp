namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0;
};
}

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

class CCObject {
public:
    CCArea* Area();
    void RemoveFromArea();
};

// keeps its own CCPlaceable: C2352 'CCObject::RemoveFromArea' : illegal call of non-static member function
class CCPlaceable : public CCObject {
public:
    int pad0;
    SmartData::Attribute attr;
    char pad1[0x658 - 0x8];
    unsigned short state;
    void ApplyWalkPatch(unsigned short state, int flag);
    void RemoveFromArea();
};

// FUNCTION: 0x00750A60
void CCPlaceable::RemoveFromArea()
{
    CCArea* area = Area();
    if (area != 0) {
        unsigned int id = attr.Get();
        if (area->trapIds.VectorContains(&id) == true) {
            id = attr.Get();
            area->trapIds.VectorRemoveValue(&id);
        }
        ApplyWalkPatch(state, 1);
        area->RemoveFromStaticObjectList(attr.Get());
    }
    CCObject::RemoveFromArea();
}

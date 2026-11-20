namespace Core {
struct Vector {
    int raw[4];
    template <class T>
    bool VectorContains(T* value);
    template <class T>
    void VectorRemoveValue(void* value);
};
}

class CCArea {
public:
    char pad0[0x670];
    Core::Vector staticObjectIds;
    Core::Vector mobileObjectIds;
    Core::Vector objectIds;
    void RemoveFromStaticObjectList(unsigned int id);
    void RemoveFromMobileObjectList(unsigned int id);
    void RemoveFromObjectLists(unsigned int objectId);
};

// FUNCTION: 0x0067FC10
void CCArea::RemoveFromObjectLists(unsigned int objectId)
{
    if (objectIds.VectorContains<unsigned int>(&objectId)) {
        objectIds.VectorRemoveValue<void*>(&objectId);
    }
    bool found = mobileObjectIds.VectorContains<unsigned int>(&objectId);
    unsigned int id = *(volatile unsigned int*)&objectId;
    if (found) {
        RemoveFromMobileObjectList(id);
    }
    if (staticObjectIds.VectorContains<unsigned int>(&objectId)) {
        RemoveFromStaticObjectList(id);
    }
}

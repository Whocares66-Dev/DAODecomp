namespace Core {
struct Vector {
    template <class T>
    void VectorRemoveValue(void* value);
};
}

class CCArea {
public:
    char pad0[0x680];
    Core::Vector mobileObjectIds;
    void RemoveFromMobileObjectList(unsigned int id);
};

// FUNCTION: 0x0067FBF0
void CCArea::RemoveFromMobileObjectList(unsigned int id)
{
    mobileObjectIds.VectorRemoveValue<void*>(&id);
}

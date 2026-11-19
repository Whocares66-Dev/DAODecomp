struct Core {
    template<class T>
    static bool __stdcall VectorContains(T* value);

    template<class T>
    void VectorRemoveValue(void* value);
};

namespace AIMaster {
class LevelList : public Core {
public:
    int Remove(unsigned int objectId);
    int pad0[4];
};
}

// FUNCTION: 0x0064B210
int AIMaster::LevelList::Remove(unsigned int objectId)
{
    if (Core::VectorContains(&objectId) == true) {
        VectorRemoveValue<void*>(&objectId);
    }
    return 1;
}

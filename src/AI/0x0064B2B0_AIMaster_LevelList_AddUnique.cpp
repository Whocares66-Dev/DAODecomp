struct Core {
    template<class T>
    int VectorIndexOf(T* value);

    template<class T>
    void VectorPushBack(void* value);
};

namespace AIMaster {
class LevelList : public Core {
public:
    int AddUnique(unsigned int objectId);
    int pad0[4];
};
}

// FUNCTION: 0x0064B2B0
int AIMaster::LevelList::AddUnique(unsigned int objectId)
{
    if (Core::VectorIndexOf<unsigned int>(&objectId) == -1) {
        VectorPushBack<void*>(&objectId);
    }
    return 1;
}

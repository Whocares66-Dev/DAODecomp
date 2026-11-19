class NxVec3;

namespace Physics {
template<class T> class PhysicsNxActorVariableSet;
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    static T s_default;
    T* first;
    T* last;
    T* end;
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
};
}

namespace Physics {

template<class T>
class VariableSetPool {
public:
    char pad0[0x14];
    ECBase::ECDynArray<PhysicsNxActorVariableSet<NxVec3>*> slots;
    unsigned int count;
    void Release(void** slot);
    void ReleaseAll();
};

// FUNCTION: 0x00823C30
template<class T>
void VariableSetPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            void** slot;
            if (i < slots.size()) {
                slot = (void**)(slots.first + i);
            } else {
                slot = (void**)&ECBase::ECDynArray<PhysicsNxActorVariableSet<NxVec3>*>::s_default;
            }
            Release(slot);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template void VariableSetPool<PhysicsNxActorVariableSet<NxVec3>>::ReleaseAll();

}

namespace Physics {

template<class T> class PhysicsNxClothVariableSet;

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
    ECBase::ECDynArray<void*> items;
    unsigned int count;
    void Release(void** slot);
    void ReleaseAll();
};

// FUNCTION: 0x00823CD0
template<class T>
void VariableSetPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            void** ref;
            if (i < items.size()) {
                ref = items.first + i;
            } else {
                ref = &ECBase::ECDynArray<void*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template void VariableSetPool<PhysicsNxClothVariableSet<float> >::ReleaseAll();

}

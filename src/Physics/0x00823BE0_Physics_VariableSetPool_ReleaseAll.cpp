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

class VariableSetPool {
public:
    void Release(void** slot);
    void ReleaseAll();
    char pad0[0x14];
    ECBase::ECDynArray<void*> items;
    unsigned int count;
};

// FUNCTION: 0x00823BE0
void VariableSetPool::ReleaseAll()
{
    unsigned int i = 0;
    for (; i < count; ++i) {
        void** slot;
        if (i < items.size()) {
            slot = items.first + i;
        } else {
            slot = &ECBase::ECDynArray<void*>::s_default;
        }
        Release(slot);
    }
    count = 0;
}

}

namespace GUI {
class ActionBarFloaty;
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

namespace GUI {

class ActionBarFloaty {
public:
    ActionBarFloaty();
};

template <class T>
class FloatyPool {
public:
    char pad0[0x14];
    ECBase::ECDynArray<ActionBarFloaty*> items;
    unsigned int count;
    void Release(void* floatyRef);
    void ReleaseAll();
};

// FUNCTION: 0x0063CCF0
template <class T>
void FloatyPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            T** ref;
            if (i < items.size()) {
                ref = items.first + i;
            } else {
                ref = &ECBase::ECDynArray<ActionBarFloaty*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template void FloatyPool<ActionBarFloaty>::ReleaseAll();

}

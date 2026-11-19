namespace GUI {
class StatsFloaty;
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

class StatsFloaty {
public:
    StatsFloaty();
};

template <class T>
class FloatyPool {
public:
    char pad0[0x14];
    ECBase::ECDynArray<StatsFloaty*> items;
    unsigned int count;
    void FreeNode(void* floatyRef);
    void FreeNodeAll();
};

// FUNCTION: 0x00A38000
template <class T>
void FloatyPool<T>::FreeNodeAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            T** ref;
            if (i < items.size()) {
                ref = items.first + i;
            } else {
                ref = &ECBase::ECDynArray<StatsFloaty*>::s_default;
            }
            FreeNode(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template void FloatyPool<StatsFloaty>::FreeNodeAll();

}

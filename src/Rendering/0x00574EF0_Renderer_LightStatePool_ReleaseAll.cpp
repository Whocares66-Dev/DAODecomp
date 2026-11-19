namespace Renderer {
class LightState;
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

namespace Renderer {

class LightStatePool {
public:
    char pad0[0x14];
    ECBase::ECDynArray<LightState*> items;
    unsigned int count;
    void Release(void* item);
    void ReleaseAll();
};

// FUNCTION: 0x00574EF0
void LightStatePool::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            LightState** ref;
            if (i < items.size()) {
                ref = items.first + i;
            } else {
                ref = &ECBase::ECDynArray<LightState*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

}

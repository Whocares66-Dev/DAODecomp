#include <string.h>

template<class T> struct FixedArray {
    T* data;
    unsigned count;
};

class MeleeRing {
public:
    struct Place {
        int pad0[2];
        bool disabled;
        bool nearOnly;
    };
    int pad0[0x12];
    FixedArray<Place*> places;
    void ClearNearOnly();
};

// FUNCTION: 0x007CB1A0
void MeleeRing::ClearNearOnly()
{
    unsigned i;
    memset(&i, 0, sizeof(i));
    if (i < places.count) {
        do {
            Place** slot = places.data + i;
            ++i;
            (*slot)->nearOnly = false;
        } while (i < places.count);
    }
}

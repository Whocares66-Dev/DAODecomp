#include <string.h>
template<class T> struct FixedArray { T* data; unsigned count; };
class MeleeRing {
public:
    struct Place { int pad0[2]; bool disabled; };
    int pad0[0x12];
    FixedArray<Place*> places;
    void ClearDisabled();
};
// FUNCTION: 0x007CB180
void MeleeRing::ClearDisabled()
{
    unsigned i;
    memset(&i, 0, sizeof(i));
    if (i < places.count) {
        do {
            Place** slot = places.data + i;
            ++i;
            (*slot)->disabled = false;
        } while (i < places.count);
    }
}

#include <intrin.h>
namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

class Core {
public:
    template<class T> void ListRemoveValue(T* value);
};

class MeleeRing {
public:
    struct Place {
        char pad0[0x18];
        unsigned int claimId;
    };
    template<class T> class FixedArray {
    public:
        T* data;
        unsigned int count;
        T& operator[](unsigned int i) {
            return !(i < count) ? ECBase::ECStaticArray<T>::s_default : data[i];
        }
    };
    char pad0[0x18];
    int countIndex;
    char pad2[0x14];
    Core claimants;
    char pad1[0x17];
    FixedArray<Place*> places;
    void ClearClaimMargin(unsigned int id);
    void ReleaseClaim(unsigned int id);
};

int g_sink;
__declspec(noinline) void MeleeRing::ClearClaimMargin(unsigned int id) { g_sink = id; }

// FUNCTION: 0x007CC000
void MeleeRing::ReleaseClaim(unsigned int id)
{
    unsigned int i = 0;
    unsigned int want = id;
    if (i < places.count) {
        _ReadWriteBarrier();
        do {
            Place* p = places[i];
            if (p->claimId == want) {
                Place* q = places[i];
                q->claimId = 0xffffffff;
            }
            i = i + 1;
        } while (i < places.count);
    }
    ClearClaimMargin(want);
    claimants.ListRemoveValue<unsigned int>(&id);
}

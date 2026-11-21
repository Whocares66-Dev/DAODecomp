namespace ECBase { template<class T> struct ECStaticArray { static T s_default; }; }
class MeleeRing {
public:
    struct Place { char pad0[0x1c]; unsigned int claimMarginId; };
    template<class T> class FixedArray {
    public:
        T* data;
        unsigned int count;
        T& operator[](unsigned int i) { return !(i < count) ? ECBase::ECStaticArray<T>::s_default : data[i]; }
    };
    char pad0[0x48];
    FixedArray<Place*> places;
    void ClearClaimMargin(unsigned int id);
};
// FUNCTION: 0x007CB1C0
void MeleeRing::ClearClaimMargin(unsigned int id) {
    unsigned int i = 0;
    if (i < places.count) {
        do {
            Place* p = places[i];
            if (p->claimMarginId == id) {
                Place* q = places[i];
                q->claimMarginId = 0xffffffff;
            }
            i = i + 1;
        } while (i < places.count);
    }
}

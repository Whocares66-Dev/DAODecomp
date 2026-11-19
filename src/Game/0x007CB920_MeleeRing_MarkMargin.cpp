// Candidate for 0x007CB920 MeleeRing::MarkMargin.

namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

class MeleeRing {
public:
    class Place {
    public:
        char pad0[0x14];
        int bodyMarginId;
    };
    struct PlaceArray {
        Place** data;
        unsigned int count;
        Place*& operator[](unsigned int i) {
            return i >= count ? ECBase::ECStaticArray<Place*>::s_default : data[i];
        }
    };
    char pad0[0x48];
    PlaceArray places;
    static unsigned int s_claimMarginPlaces;
    unsigned int WrapPlaceIndex(int index);
    void MarkMargin(int low, int high, unsigned int id);
};

// FUNCTION: 0x007CB920
void MeleeRing::MarkMargin(int low, int high, unsigned int id)
{
    static unsigned int s_markMarginPlaces = 1;
    unsigned int mx = s_markMarginPlaces;
    if (s_markMarginPlaces <= s_claimMarginPlaces)
        mx = s_claimMarginPlaces;
    int i = low;
    int n = mx + 1;
    do {
        unsigned int idx = WrapPlaceIndex(i);
        if (places[idx]->bodyMarginId == -1)
            places[idx]->bodyMarginId = id;
        i = i - 1;
        n = n - 1;
    } while (n != 0);
    unsigned int k = 0;
    do {
        unsigned int idx = WrapPlaceIndex(k + high);
        if (places[idx]->bodyMarginId == -1)
            places[idx]->bodyMarginId = id;
        k = k + 1;
    } while (k <= mx);
}

namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

class MeleeRing {
public:
    class Place {
    public:
        char pad0[0x1c];
        unsigned int claimMarginId;
    };
    struct PlaceArray {
        Place** data;
        unsigned int count;
        __forceinline Place*& operator[](unsigned int i) {
            return i >= count ? ECBase::ECStaticArray<Place*>::s_default : data[i];
        }
    };
    char pad0[0x14];
    float degreesPerPlace;
    int countIndex;
    float disabledStart;
    float disabledEnd;
    char pad1[0x24];
    PlaceArray places;
    static unsigned int s_claimMarginPlaces;
    unsigned int WrapPlaceIndex(int index);
    void MarkClaimMargin(int from, int to, unsigned int id);
};

// FUNCTION: 0x007CB870
void MeleeRing::MarkClaimMargin(int from, int to, unsigned int id)
{
    unsigned int i = 0;
    do {
        unsigned int w = WrapPlaceIndex(from);
        if (places[w]->claimMarginId == 0xffffffff)
            places[w]->claimMarginId = id;
        ++i;
        --from;
    } while (i <= s_claimMarginPlaces);

    i = 0;
    do {
        unsigned int w = WrapPlaceIndex(i + to);
        if (places[w]->claimMarginId == 0xffffffff)
            places[w]->claimMarginId = id;
        ++i;
    } while (i <= s_claimMarginPlaces);
}

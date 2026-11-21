namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

class MeleeRing {
public:
    class Place;

    struct PlaceArray {
        Place** data;
        unsigned int count;

        __forceinline Place*& operator[](unsigned int index)
        {
            if (index >= count)
                return ECBase::ECStaticArray<Place*>::s_default;
            return data[index];
        }
    };

    char pad0[0x48];
    PlaceArray places;

    bool PlaceFree(Place* place, unsigned int id, bool nearOK);
    unsigned int WrapPlaceIndex(int index);
    bool RunFree(int start, unsigned int span, unsigned int id, bool nearOK);
};

// FUNCTION: 0x007CB010
bool MeleeRing::RunFree(int start, unsigned int span, unsigned int id, bool nearOK)
{
    bool free = true;
    unsigned int distance = 1;
    unsigned int halfSpan = span >> 1;
    if (halfSpan >= distance) {
        int left = start - 1;
        do {
            unsigned int rightIndex = WrapPlaceIndex(start + distance);
            unsigned int leftIndex = WrapPlaceIndex(left);
            if (PlaceFree(places[rightIndex], id, nearOK) &&
                PlaceFree(places[leftIndex], id, nearOK)) {
                free = true;
            } else {
                free = false;
                break;
            }
            --left;
            ++distance;
        } while (distance <= halfSpan);
    }
    return free;
}

namespace ECBase {
template <class T> struct ECStaticArray {
    static T s_default;
};
}

template <class T> struct FixedArray {
    T* data;
    unsigned int count;
    __forceinline T& operator[](unsigned int i) { return *(i >= count ? &ECBase::ECStaticArray<T>::s_default : data + i); }
};

class MeleeRing {
public:
    class Place {
    public:
        char pad0[0x14];
        unsigned int bodyMarginId;
    };
    char pad0[0x48];
    FixedArray<Place*> places;
    void ClearBodyMargin(unsigned int id);
};

// FUNCTION: 0x007CB200
void MeleeRing::ClearBodyMargin(unsigned int id)
{
    unsigned int i = 0;
    while (i < places.count) {
        if (places[i]->bodyMarginId == id) {
            
            places[i]->bodyMarginId = 0xffffffff;
        }
        ++i;
    }
}



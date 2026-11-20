// Candidate for 0x007CBBF0 MeleeRing::ClearBody.

namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
}

class MeleeRing {
public:
    struct Place {
        char pad0[0xC];
        struct Body { unsigned int id; float distance; __forceinline void Clear() { distance = 65505.0f; id = 0xffffffff; } } body;

    };
    template<class T> class FixedArray {
    public:
        T* data;
        unsigned int count;
        T& operator[](unsigned int i) {
            return !(i < count) ? ECBase::ECStaticArray<T>::s_default : data[i];
        }
    };
    char pad0[0x48];
    FixedArray<Place*> places;
    void ClearBodyMargin(unsigned int id);
    void ClearBody(unsigned int id);
};

// FUNCTION: 0x007CBBF0
void MeleeRing::ClearBody(unsigned int id)
{
    float k = 65505.0f;
    unsigned int i = 0;
    if (i < places.count) {
        do {
            Place* p = places[i];
            if (p->body.id == id) {
                Place* q = places[i];
                q->body.Clear();
            }
            i = i + 1;
        } while (i < places.count);
    }
    ClearBodyMargin(id);
}



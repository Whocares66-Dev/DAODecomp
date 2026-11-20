namespace Core {
template<class T> class ListQueue {
public:
    char pad0[0x10];
};
}

class Stub {
public:
    unsigned int GetDword_0x8();
};

namespace ECBase {
template<class T> class ECStaticArray {
public:
    static T s_default;
};
}

class MeleeRing {
public:
    struct PlaceHead {
        char pad0[8];
        bool disabled;
        bool unk9;
        char padA[2];
    };
    struct Slot {
        int id;
        float val;
    };
    class Place : public PlaceHead {
    public:
        Slot slot;
        int unk14;
        int unk18;
        int unk1C;
    };
    char pad0[0x10];
    float radius;
    float degreesPerPlace;
    int countIndex;
    float disabledStart;
    char pad1[8];
    bool updateAlways;
    char pad2[7];
    Core::ListQueue<unsigned int> claimants;
    char pad3[8];
    struct PlaceArray {
        Place** data;
        unsigned int count;
        __forceinline unsigned int Size() const { return count; }
        __forceinline Place* At(unsigned int i)
        {
            return *(i >= count ? &ECBase::ECStaticArray<Place*>::s_default : &data[i]);
        }
    } places;
    __forceinline Place* PlaceAt(unsigned int i) { return places.At(i); }
    __forceinline static void SetId(int* dst) { *dst = -1; }
    void Clear();
};

// FUNCTION: 0x007CBDD0
void MeleeRing::Clear()
{
    if (((Stub*)&claimants)->GetDword_0x8() > 0)
        return;
    if (updateAlways)
        return;
    for (unsigned int i = 0; i < places.Size();) {
        PlaceAt(i)->disabled = false;
        PlaceAt(i)->unk9 = false;
        Place* p = PlaceAt(i);
        Slot* s = &p->slot;
        s->val = 65505.0f;
        s->id = -1;
        PlaceAt(i)->unk14 = -1;
        PlaceAt(i)->unk18 = -1;
        PlaceAt(i++)->unk1C = -1;
    }
}

#include <intrin.h>


namespace std {
template<class T> class vector {
public:
    unsigned int size();
    int unk0;
    T* first;
    T* last;
    T& operator[](unsigned int i) {
        unsigned int n = first == 0 ? 0 : (unsigned int)(last - first);
        // Preserve the checked accessor's size evaluation after the check is folded.
        if (!(i < n)) _ReadWriteBarrier(); else _ReadWriteBarrier();
        return first[i];
    }
};
}

class EffectList {
public:
    void CollectMatchingEffects(void* outEffects, int type, unsigned char includeInvalid, int creator, int field44, int effectId, int durationType);
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
    virtual EffectList* vf08();
    virtual int GetDefaultEffectFlags();

    void CollectMatchingEffects(void* outEffects, int type, int creator, int field44, int effectId, int durationType);
};

// FUNCTION: 0x00A64D10
void EffectsHolder::CollectMatchingEffects(void* outEffects, int type, int creator, int field44, int effectId, int durationType)
{
    EffectList* list = this->vf08();
    if (list != 0) {
        list->CollectMatchingEffects(outEffects, type, 0, creator, field44, effectId, durationType);
        std::vector<unsigned int>* v = (std::vector<unsigned int>*)outEffects;
        unsigned int i = 0;
        if (v->size() > 0) {
            do {
                (*v)[i];
                ++i;
            } while (i < v->size());
        }
    }
}




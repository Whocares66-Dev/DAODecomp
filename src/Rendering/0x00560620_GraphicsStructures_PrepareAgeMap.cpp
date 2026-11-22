namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace GraphicsStructures {
struct AgeMapKey {
    float f0;
    float f4;
    int pad8[4];
    float f18;
    float f1C;
};
}
using GraphicsStructures::AgeMapKey;

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* begin;
    T* end;
    unsigned int size();
};
}

namespace GraphicsStructures {
void __stdcall PrepareAgeMap(void* ageMap);
}

void __cdecl _invalid_parameter_noinfo();

__forceinline AgeMapKey* ElemAtOff(std::vector<AgeMapKey>* v, unsigned int i, unsigned int off)
{
    if (i < (v->begin == 0 ? 0u : (unsigned int)(v->end - v->begin)))
    {
        if (!(i < (v->begin == 0 ? 0u : (unsigned int)(v->end - v->begin))))
            _invalid_parameter_noinfo();
        return &v->begin[i];
    }
    return &ECBase::ECDynArray<AgeMapKey>::s_default;
}

__forceinline AgeMapKey* ElemAtFirst(std::vector<AgeMapKey>* v)
{
    AgeMapKey* p;
    if (v->begin == 0 || (v->end - v->begin) == 0) {
        p = &ECBase::ECDynArray<AgeMapKey>::s_default;
    } else {
        if (!(0u < (unsigned int)(v->end - v->begin)))
            _invalid_parameter_noinfo();
        p = v->begin;
    }
    return p;
}

// FUNCTION: 0x00560620
void __stdcall GraphicsStructures::PrepareAgeMap(void* ageMap)
{
    std::vector<AgeMapKey>* v = (std::vector<AgeMapKey>*)ageMap;
    ElemAtFirst(v)->f4 = 0.0f;
    ElemAtFirst(v)->f18 *= 0.5;
    ElemAtFirst(v)->f1C *= 0.5;
    unsigned int i = 1;
    if (v->size() > i) {
        unsigned int off = 0x20;
        do {
            AgeMapKey* a = ElemAtOff(v, i, off);
            AgeMapKey* b = ElemAtOff(v, i - 1, off - 0x20);
            AgeMapKey* c = ElemAtOff(v, i, off);
            c->f4 = (float)(1.0 / (a->f0 - b->f0));
            ElemAtOff(v, i, off)->f18 *= 0.5;
            ElemAtOff(v, i, off)->f1C *= 0.5;
            ++i;
            off += 0x20;
        } while (i < v->size());
    }
}

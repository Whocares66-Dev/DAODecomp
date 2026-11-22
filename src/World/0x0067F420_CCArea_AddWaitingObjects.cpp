extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x0067F420 CCArea::AddWaitingObjects.

class CCArea;

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    int unk1;
    static T s_default;
    void RemoveAt(unsigned int index);
    __forceinline unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end-begin); }
    __forceinline T& at(unsigned int i) { if (!(i<size())) _invalid_parameter_noinfo(); return begin[i]; }
    __forceinline T& operator[](unsigned int i) { if(i<size()) return at(i); return s_default; }
};
}

class CCPlaceable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8(CCArea* area, void* pos, int flag);
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
};

class CCCreature {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8(CCArea* area, void* pos, int flag);
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
};

class CCArea {
public:
    char pad0[0x240];
    ECBase::ECDynArray<CCPlaceable*> waitingPlaceables;
    ECBase::ECDynArray<CCCreature*> waitingCreatures;
    bool AddWaitingObjects();
};

// FUNCTION: 0x0067F420
bool CCArea::AddWaitingObjects()
{
    CCArea* self = this;
    bool placeableMoved = false;
    unsigned int count;
    unsigned int i = 0;
    CCPlaceable* pl;
    CCCreature* cr;

    ECBase::ECDynArray<CCPlaceable*>* arr = &self->waitingPlaceables;
    CCPlaceable** pv = arr->begin;
    if (pv == 0)
        (volatile unsigned int&)count = 0;
    else
        (volatile unsigned int&)count = arr->size();
    if (i < count) {
        do {
            CCPlaceable** entry = &(*arr)[i];
            pl = *entry;
            pl->vf14C();
            if (*((char*)pl + 0x6d4) != 0) {
                pl->vfF8(self, (char*)pl + 0x120, 0);
                arr->RemoveAt(i);
                count--;
            } else {
                placeableMoved = true;
                i++;
            }
        } while (i < count);
    }
    bool creatureMoved = false;
    ECBase::ECDynArray<CCCreature*>* carr = &self->waitingCreatures;
    i = 0;
    CCCreature** cv = carr->begin;
    if (cv == 0)
        (volatile unsigned int&)count = 0;
    else
        (volatile unsigned int&)count = carr->size();
    if (i < count) {
        do {
            CCCreature** entry = &(*carr)[i];
            cr = *entry;
            if (*((int*)cr + 0x7bc / 4) != 0)
                cr->vf14C();
            if (placeableMoved || *((int*)cr + 0x7bc / 4) != 0) {
                creatureMoved = true;
                i++;
            } else {
                __declspec(align(16)) struct { float x, y, z, w; } p;
                p.x = *((float*)cr + 0x120 / 4);
                p.y = *((float*)cr + 0x124 / 4);
                p.z = *((float*)cr + 0x128 / 4);
                cr->vfF8(self, &p, 0);
                carr->RemoveAt(i);
                count--;
            }
        } while (i < count);
    }
    return placeableMoved || creatureMoved;
}







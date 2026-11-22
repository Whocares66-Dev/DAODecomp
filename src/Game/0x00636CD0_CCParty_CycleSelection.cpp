extern "C" void __cdecl _invalid_parameter_noinfo();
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
    virtual void vfF8();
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
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual void vf1C0();
    virtual void vf1C4();
    virtual void vf1C8();
    virtual void vf1CC();
    virtual int IsDead();
    unsigned char pad4[0x7f9-4];
    bool controllable;
};
namespace std {
template<class T> struct vector {
    int unk0;
    T* begin;
    T* end;
    bool empty() const;
    __forceinline unsigned int Size() const { return begin == 0 ? 0 : end - begin; }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return begin[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void* At(unsigned int index);
    __forceinline T& GetAt(unsigned int i) {
        if (i < Size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
class Core {
public:
    template<class T> int VectorIndexOf(T* value);
    template<class T> T* VectorAt(unsigned int index);
};
namespace SmartData {
template<class T> class Attribute {
public:
    int pad[3];
    T value;
    __declspec(noinline) T& Get() { return value; }
};
}

class CClientExoApp {
public:
    int GetControlledCreatureId();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int pad0[0xc8 / 4];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> > members;
    unsigned char SetSelection(unsigned int id, unsigned char click, int arg);
    bool CycleSelection(int step);
};

// FUNCTION: 0x00636CD0
bool CCParty::CycleSelection(int step)
{
    CClientExoApp* app = g_clientExoApp;
    CCParty* self = this;
    if (app == 0) {
        return false;
    }
    ECBase::ECDynArray<unsigned int>* vec = &self->members.Get();
    if (!members.Get().empty()) {
        volatile unsigned int local = (unsigned int)app->GetControlledCreatureId();
        unsigned int count = vec->Size();
        unsigned int index = (unsigned int)((Core*)vec)->VectorIndexOf((unsigned int*)&local);
        if (index != 0xffffffff) {
            unsigned int* p;
            CCCreature* creature;
            do {
                do {
                    do {
                        index = (index + count + step) % count;
                        p = &vec->GetAt(index);
                    } while (*(int*)p == -1);
                    p = &vec->GetAt(index);
                    if (*p == local)
                        goto done;
                    p = &vec->GetAt(index);
                    creature = g_clientExoApp->GetCreatureById(*p);
                } while (!creature->controllable);
            } while (creature->IsDead() != 0);
        done:
            unsigned int* q = ((Core*)vec)->VectorAt<unsigned int>(index);
            self->SetSelection(*q, 1, 1);
            return true;
        }
    }
    return false;
}

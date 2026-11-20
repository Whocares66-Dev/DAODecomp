extern "C" void __cdecl _invalid_parameter_noinfo();
struct Stub {
    void* GetAddress_0xC();
};

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    unsigned int size();
};
}

namespace ECBase {
template <class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T& Elem(unsigned int i) {
        if (i < Count()) return (*this)[i];
        return s_default;
    }
    static T s_default;
};
}

// Stand-in with the virtual slot that ClearUpdated calls (slot 9, +0x24).
namespace SmartData {
class IAttribute {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void NotifyObservers();
};
}

class CodexEntry {
public:
    int pad0[0xd4 / 4];
    SmartData::IAttribute unkD4;
};

class CodexGroup {
public:
    int pad0[0x8c / 4];
    SmartData::IAttribute updated;
    int pad90[3];
    Stub codexList;
    void ClearUpdated();
};

// FUNCTION: 0x006EC900
void CodexGroup::ClearUpdated()
{
    ECBase::ECDynArray<CodexEntry*>* list = (ECBase::ECDynArray<CodexEntry*>*)((Stub*)&codexList)->GetAddress_0xC();
    unsigned int i = 0;
    if (((std::vector<unsigned int>*)list)->size() > 0) {
        do {
            *(char*)((Stub*)((char*)list->Elem(i) + 0xd4))->GetAddress_0xC() = 0;
            CodexEntry* e = list->Elem(i);
            e->unkD4.NotifyObservers();
            ++i;
        } while (i < ((std::vector<unsigned int>*)list)->size());
    }
    *(char*)((Stub*)&updated)->GetAddress_0xC() = 0;
    updated.NotifyObservers();
}

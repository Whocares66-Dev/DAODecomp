extern "C" void __cdecl _invalid_parameter_noinfo();
#include <windows.h>

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int allocator;
    T* first;
    T* last;
    T* end;
    unsigned int size() { if (!first) return 0; return (last-first); }
    T& operator[](unsigned int i) { if (i < size()) return first[i]; static T fallback; return fallback; }
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool);
    static T s_default;
    int pad; T* first; T* last;
    unsigned int size() { if (!first) return 0; return last-first; }
    T& Checked(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } T& operator[](unsigned int i) { if (i < size()) return Checked(i); return s_default; }
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
    char pad[0x10];
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CCItem;
class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    CCItem* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCItem {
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
    void BuildOnHitEvents(std::vector<void*>* out, unsigned int p1, unsigned int p2);
    void QueueOnHitEvents(unsigned int param_1, unsigned int param_2);
    SmartData::Attribute attr4;
    char pad1[0x4bc - 0x14];
    Stub runeSlots;
};

// FUNCTION: 0x00758180
void CCItem::QueueOnHitEvents(unsigned int param_1, unsigned int param_2)
{
    std::vector<void*> local(0);
    BuildOnHitEvents(&local, param_1, param_2);
    for (unsigned int i = 0; i < local.size(); ++i) {
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, attr4.Get(), attr4.Get(), 10, (int)local[i]);
    }
    ((ECBase::ECDynArray<unsigned int>*)&local)->Clear(0);
    ECBase::ECDynArray<unsigned int>* arr = (ECBase::ECDynArray<unsigned int>*)runeSlots.GetAddress_0xC();
    unsigned int count = arr->size();
    for (unsigned int k = 0; k < count; ++k) {
        CCItem* item = g_clientExoApp->GetItemById((*arr)[k]);
        if (item) item->QueueOnHitEvents(param_1, param_2);
    }    vf64();
}







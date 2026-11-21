#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();


namespace std {
struct wstring {
    int unk0;
    int unk4;
    int unk8;
    wchar_t buf[8];
    wstring();
    ~wstring();
};
}

class CreatureProperty;
class C2DASource;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void ReserveIfAboveSize(unsigned int n);
    void DeleteAllVirtual(bool freeStorage);
    int unk0;
    T* begin;
    T* end;
    int unkC;
    static T s_default;
    unsigned size() const { return begin ? unsigned(end-begin) : 0; }
    T& operator[](unsigned row) { if (!(row < size())) _invalid_parameter_noinfo(); return begin[row]; }
    __forceinline T* At(unsigned row) { if (row < size()) return &(*this)[row]; return &s_default; }
};
}

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int vfunction6();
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
    virtual void GetStringByRowIndex(unsigned int row, unsigned int id, std::wstring* out);
    virtual void vf44();
    virtual void GetIntByRowIndex(unsigned int row, unsigned int id, int* out);
};

struct CRules {
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class CreatureProperty {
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
    virtual void SetValue(int which, int value);
    static CreatureProperty* Create(std::wstring* a, std::wstring* b, ECBase::ECDynArray<CreatureProperty*>* c, void* d, int e);
    void SetLimitsFromRow(void* table, unsigned int row);
};

class CreatureProperties {
public:
    static void LoadDefinitions();
    static int s_defaultPropertyCount;
    static ECBase::ECDynArray<CreatureProperty*> s_defaultProperties;
};

// FUNCTION: 0x007964F0
void __cdecl CreatureProperties::LoadDefinitions(void)
{
    int value;
    C2DASource* table = g_rules->gdaStore->FindTable(0x62);
    int count = table->vfunction6();
    s_defaultPropertyCount = count;
    s_defaultProperties.ReserveIfAboveSize(count);
    for (int row = 0; row < count; ++row) {
        std::wstring name;
        table->GetStringByRowIndex(row, 0x1f872a59, &name);
        std::wstring type;
        table->GetStringByRowIndex(row, 0x12a02374, &type);
        table->GetIntByRowIndex(row, 0x106ccdd5, &value);
        CreatureProperty* p = CreatureProperty::Create(&type, &name, &s_defaultProperties, 0, value);
        if (p) {
            p->SetLimitsFromRow(table, row);
        }
    }
    for (int row = 0; row < count; ++row) {
        int a = 0;
        int b = 0;
        table->GetIntByRowIndex(row, 0x7a3df160, &a);
        table->GetIntByRowIndex(row, 0xe24b074d, &b);
        if (b != 0 || a != 0) {
            _ReadWriteBarrier();
            CreatureProperty** pp = s_defaultProperties.At(row);
            CreatureProperty* p = *pp;
            if (p != 0) {
                p->SetValue(0, a);
                p->SetValue(1, b);
            }
        }
    }
}



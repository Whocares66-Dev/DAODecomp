#include <intrin.h>
// CRules carries an older, shorter declaration of the table interface.
#define C2DASource CRulesC2DASource
#include "CRules.h"
#undef C2DASource
#include "C2DASource.h"
// This translation unit uses the default-construction overload of the engine
// string; the shared header currently declares only its narrow-string overload.
#define wstring(...) wstring()
#include "CreatureProperty.h"
#undef wstring
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();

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
extern CRules* g_rules;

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
    C2DASource* table = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0x62));
    // vf14 is the row-count slot; its shared declaration omits the result.
    typedef int (__thiscall *RowCount)(C2DASource*);
    int count = reinterpret_cast<RowCount>((*reinterpret_cast<void***>(table))[5])(table);
    s_defaultPropertyCount = count;
    s_defaultProperties.ReserveIfAboveSize(count);
    for (int row = 0; row < count; ++row) {
        std::wstring name;
        table->GetStringByRowIndex(row, 0x1f872a59, &name);
        std::wstring type;
        table->GetStringByRowIndex(row, 0x12a02374, &type);
        table->GetIntByRowIndex(row, 0x106ccdd5, &value);
        CreatureProperty* p = CreatureProperty::Create(reinterpret_cast<String*>(&type), &name, reinterpret_cast<std::vector<CreatureProperty*>*>(&s_defaultProperties), 0, value);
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
                p->SetRegenerationParameter(0, a);
                p->SetRegenerationParameter(1, b);
            }
        }
    }
}

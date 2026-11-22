extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();

#include <vector>
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* capacity;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& Checked(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < this->size()) return this->Checked(i);
        return s_default;
    }
};
}



#include "CRules.h"
extern CRules* g_rules;

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class O>
class Attribute {
public:
    int pad[4];
    T Get();
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;

namespace SmartData {
template<class E, class L, class S, class N>
class Attribute<ECBase::ECDynArray<E>, L, S, N> {
public:
    int pad0[3];
    ECBase::ECDynArray<E> value;
    __declspec(noinline) ECBase::ECDynArray<E>& Get() { return value; }
};
}
typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> RuneSlots;
typedef SmartData::Attribute<ECBase::ECDynArray<AttrInt>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Properties;

class CDataArrays {
public:
    int pad[8];
    void SetObject(int index, unsigned int value);
    void SetInteger(int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    unsigned int target;
    char pad2[0x24];
};

class CCItem {
public:
    char pad0[4];
    AttrInt field4;
    char pad1[0x680 - 0x14];
    Properties properties;
    Properties propertyPowers;
    void BuildOnHitEvents(std::vector<CScriptEvent*>* param_1, unsigned int* param_2, unsigned int param_3);
};

// FUNCTION: 0x00757FC0
void CCItem::BuildOnHitEvents(std::vector<CScriptEvent*>* param_1, unsigned int* param_2, unsigned int param_3)
{
    CCItem* self = this;
    _ReadWriteBarrier();
    C2DASource* table = g_rules->gdaStore->FindTable(0x6b);
    unsigned int i = 0;
    if (table == 0) {
        return;
    }
    ECBase::ECDynArray<AttrInt>* arr = &self->properties.Get();
    unsigned int count;
    if (arr->first == 0) count = 0;
    else count = (unsigned int)(arr->last - arr->first);
    _ReadWriteBarrier();
    if (i >= count) {
        return;
    }
    int off = 0;
    do {
        int rowId = (*arr)[i].Get();
        unsigned int hit = 0;
        table->GetIntByRowId(rowId, 0x4fe5e973, (int*)&hit);
        if (hit == 2) {
            CScriptEvent* ev = new CScriptEvent();
            ev->type = 0x41;
            ev->creator = param_3;
            ev->SetObject(0, param_3);
            ev->SetInteger(0, rowId);
            ECBase::ECDynArray<AttrInt>* arr2 = &((CCItem* volatile&)self)->propertyPowers.Get();
            int pw = (*arr2)[i].Get();
            ev->SetInteger(1, pw);
            unsigned int obj = ((CCItem* volatile&)self)->field4.Get();
            ev->SetObject(1, obj);
            ev->target = param_2[1];
            param_1->push_back(ev);
        }
        off += 0x10;
        i++;
    } while (i < count);
}

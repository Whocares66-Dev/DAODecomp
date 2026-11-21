extern "C" void _invalid_parameter_noinfo();
// Candidate for 0x007AF6C0 PartyTactics::ListItems.

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* begin;
    T* end;
    int pad1;
    explicit vector(unsigned int n);
    void _Tidy() throw();
    void push_back(const T& v);
    __forceinline unsigned int size() const { unsigned int n=0; if(begin) n=(unsigned int)(end-begin); return n; }
    __forceinline T& operator[](unsigned int i) { if (!(i<size())) _invalid_parameter_noinfo(); return begin[i]; }
    ~vector() { _Tidy(); }
};
}

#include "CRules.h"

extern CRules* g_rules;

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class A, class B, class C> class Attribute {
public:
    int pad[3];
    T value;
    T Get();
};
}

namespace SmartData {
template<class T, class A, class B, class C>
__declspec(noinline) T Attribute<T,A,B,C>::Get() { return value; }
}

class CCItem {
public:
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemId;
    int pad1[(0x660 - 4 - 0x10) / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ability;
};

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline ECDynArray(unsigned int n) : std::vector<T>(n) {}
    T* At(unsigned int i);
    static T s_default;
    __forceinline T& operator[](unsigned int i) { if(i < size()) return std::vector<T>::operator[](i); return s_default; }
};
}



class ItemLocation {
public:
    void AppendItemsTo(void* outVector);
};

class CCParty {
public:
    int pad0[0x20c / 4];
    ItemLocation* inventory;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class PartyTactics {
public:
    static unsigned int TargetTypeToAbilityTargetBit(unsigned int targetType);
    static bool __cdecl ListItems(int target, std::vector<unsigned int>* out);
};

// FUNCTION: 0x007AF6C0
bool __cdecl PartyTactics::ListItems(int target, std::vector<unsigned int>* out)
{
    C2DASource* table = g_rules->gdaStore->FindTable(1);
    unsigned int index = 0;
    if (table) {
        unsigned int bit = PartyTactics::TargetTypeToAbilityTargetBit(target);
        ECBase::ECDynArray<CCItem*> items(0);
        CCParty* party = g_clientExoApp->GetParty();
        party->inventory->AppendItemsTo(&items);
        for (; index < items.size(); ++index) {
            if (items[index] != 0) {
                CCItem* item = items[index];
                int rowId = item->ability.Get();
                if (rowId != 0) {
                    int col1;
                    int col2;
                    bool ok1 = table->GetIntByRowId(rowId, 0xf642429, &col1);
                    bool ok2 = table->GetIntByRowId(rowId, 0x50a30845, &col2);
                    if ((ok1 & ok2) && col2 != 0 && (col1 & bit) != 0) {
                        if (out == 0) {
                            return true;
                        }
                        CCItem& current = **items.At(index);
                        const unsigned int& id = current.itemId.Get();
                        out->push_back(id);
                    }
                }
            }
        }
    }
    return false;
}

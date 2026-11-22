// Candidate for 0x007AEB50 PartyTactics::ListConditions. Check: python tools/daocheck.py <this file>

#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int pad0;
    T* first;
    T* last;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(((char*)last - (char*)first) >> 2); }
    __forceinline T& operator[](unsigned int i) {
        T* p = first;
        if (p == 0 || i >= size()) return s_default;
        _ReadWriteBarrier();
        return p[i];
    }
};

}

class C2DASource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int GetRowCount();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual bool GetIntByRowId(unsigned rowId, unsigned column, int* out);
    virtual bool GetBoolByRowId(unsigned rowId, unsigned column, unsigned char* out);
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual bool GetIntByRowIndex(int row, unsigned column, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int pad0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

namespace SmartData {
template<class T> class Attribute {
public:
    int pad0[3];
    T value;
    __declspec(noinline) T& Get() { return value; }
};
}

class CCParty {
public:
    char pad0[0x244];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> > poolMembers;
    int GetPartyPoolCount();
    unsigned int GetHero();
};

class CClientExoApp {
public:
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;

class PartyTactics {
public:
    static bool ListConditions(int conditionBase, int target, std::vector<unsigned int>* ids, std::vector<unsigned int>* objects);
};

// FUNCTION: 0x007AEB50
bool PartyTactics::ListConditions(int conditionBase, int target, std::vector<unsigned int>* ids, std::vector<unsigned int>* objects)
{
    struct { int active; int base; unsigned object; int count; } values;
    bool result = false;
    C2DASource* table = g_rules->gdaStore->FindTable(0x89);
    if (table != 0) {
        CCParty* party = g_clientExoApp->GetParty();
        values.count = table->GetRowCount();
        int row = 0;
        if (values.count > 0) do {
            unsigned int rowId = 0;
            unsigned char perMember;
            unsigned char allowsTargetOne;
            table->GetIntByRowIndex(row, 0x66fbc936, (int*)&rowId);
            bool ok = table->GetIntByRowId(rowId, 0x2a1af533, &values.active);
            ok = ok & table->GetIntByRowId(rowId, 0x56bb2ec7, &values.base);
            ok = ok & table->GetBoolByRowId(rowId, 0x1f36ea4e, &perMember);
            ok = ok & table->GetBoolByRowId(rowId, 0x0a7453a1, &allowsTargetOne);
            if (ok && values.active != 0 && values.base == conditionBase &&
                (allowsTargetOne == 1 || target != 1)) {
                if (perMember != 0) {
                    for (int idx = 0; idx < party->GetPartyPoolCount(); ++idx) {
                        unsigned int memberId = party->poolMembers.Get()[idx];
                        unsigned int heroId = party->GetHero();
                        if (memberId != heroId) {
                            result = true;
                            if (ids == 0) {
                                return true;
                            }
                            ids->push_back(rowId);
                            if (objects != 0) {
                                values.object = memberId;
                                objects->push_back(values.object);
                            }
                        }
                    }
                } else {
                    result = true;
                    if (ids == 0) {
                        return true;
                    }
                    ids->push_back(rowId);
                    if (objects != 0) {
                        values.object = 0xffffffff;
                        objects->push_back(values.object);
                    }
                }
            }
            ++row;
        } while (row < values.count);
    }
    return result;
}

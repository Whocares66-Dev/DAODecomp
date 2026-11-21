#include "C2DASource.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T>
class ECDynArray {
public:
    static T s_default;
};
}

// Candidate for 0x007AEF50 PartyTactics::ListModalAbilities. Check: python tools/daocheck.py <this file>

namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size();
    void push_back(const T& v);
    __forceinline unsigned int count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i) { if (!(i < count())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& checked(unsigned int i) { if (i < count()) return (*this)[i]; return ECBase::ECDynArray<T>::s_default; }
};
}



class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct RulesData {
    int unk0;
    GdaStore* gdaStore;
};

extern RulesData* g_rules;

class CCCreatureStats {
public:
    std::vector<unsigned int>* GetAbilityVector(int abilityType);
};

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute stats;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class PartyTactics {
public:
    static bool __cdecl ListModalAbilities(unsigned int creature, void* out);
};

// FUNCTION: 0x007AEF50
bool __cdecl PartyTactics::ListModalAbilities(unsigned int creature, void* out)
{
    bool result = false;
    unsigned int idx;
    CCCreature* obj = g_clientExoApp->GetCreatureById(creature);
    if (obj != 0) {
        CCCreatureStats* stats = obj->stats.Get();
        C2DASource* table = g_rules->gdaStore->FindTable(1);
        if (stats != 0 && table != 0) {
            for (unsigned int slot = 1; slot <= 3; ++slot) {
                std::vector<unsigned int>* v = stats->GetAbilityVector(slot);
                for (idx = 0; idx < v->size(); ++idx) {
                    unsigned int rowId = v->checked(idx);
                    int c;
                    int d;
                    bool ok1 = table->GetIntByRowId(rowId, 0xacefc4c2, &c);
                    bool ok2 = table->GetIntByRowId(rowId, 0x50a30845, &d);
                    if ((ok1 & ok2) && c == 2 && d != 0) {
                        result = true;
                        if (out == 0) {
                            return true;
                        }
                        unsigned int copy = rowId;
                        ((std::vector<unsigned int>*)out)->push_back(copy);
                    }
                }
            }
        }
    }
    return result;
}


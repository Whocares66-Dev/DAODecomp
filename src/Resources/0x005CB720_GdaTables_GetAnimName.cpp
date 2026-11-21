#include "CRules.h"  // verified class header (tools/adopt.py)


extern CRules* g_rules;
extern unsigned char g_animNamesLoaded;
extern int g_emptyString;

namespace stdext {
template<class K, class V> class hash_map {
public:
    bool count(const K* key);
};
}

namespace std {
template<class K, class V> class map {
public:
    V* find_or_default(const K* key);
};
}

class GdaTables {
public:
    static unsigned char __cdecl LoadAnimNames();
    static void* GetAnimName(unsigned int animId, unsigned char* flag);
    static std::map<unsigned int, int> s_animNameById;
};

__forceinline bool HasAnimNameKey(const unsigned int* key)
{
    return g_rules != 0 && ((stdext::hash_map<unsigned int, int>*)&GdaTables::s_animNameById)->count(key);
}

// FUNCTION: 0x005CB720
void* GdaTables::GetAnimName(unsigned int animId, unsigned char* flag)
{
    *flag = 0;
    if (g_animNamesLoaded == 0) {
        if (!LoadAnimNames()) {
            return &g_emptyString;
        }
    }
    if (!HasAnimNameKey(&animId)) {
        return &g_emptyString;
    }
    *flag = 1;
    return s_animNameById.find_or_default(&animId);
}

#include <windows.h>

extern int g_emptyString;
extern int DAT_00c32570;
extern int DAT_00c32574;
extern int DAT_00c3256c;

struct NodePair {
    void* first;
    int second;
};

namespace stdext {
template <class K, class V>
class hash_map {
public:
    void lower_bound(NodePair* out, unsigned int* key);
};
}

namespace ECBase {
template <class K, class V>
class ECHashMap : public stdext::hash_map<K, V> {
public:
    void* Find(K* key);
};
}

class HashMapUIntToString : public ECBase::ECHashMap<unsigned int, int> {
public:
    char pad[0x48];
};

void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
class NamedMemberLookup {
public:
    static void* __stdcall GetMemberName(void* unused, unsigned int id);
    static HashMapUIntToString s_memberNames;
};
}

// FUNCTION: 0x00407350
void* __stdcall SmartData::NamedMemberLookup::GetMemberName(void* unused, unsigned int id)
{
    NodePair it;
    if (DAT_00c32574 != 0) {
        int iVar1 = DAT_00c32570;
        s_memberNames.lower_bound(&it, &id);
        if (it.first == 0 || it.first != (void*)&DAT_00c3256c) {
            _invalid_parameter_noinfo();
        }
        if (it.second != iVar1) {
            return s_memberNames.Find(&id);
        }
    }
    return &g_emptyString;
}

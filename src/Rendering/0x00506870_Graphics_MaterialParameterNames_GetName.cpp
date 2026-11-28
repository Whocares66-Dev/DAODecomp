// best attempt, score 4 (0 = match), Claude Sonnet (subscription): 0 bytes
// differ (score 4). Only remaining reference problem: NAME: 0x00C31194
// Graphics::MaterialParameterNames::GetName::s_emptyName - the function-local
// static compiles to ?s_emptyName@?L@??GetName@... (scope id 'L', not a digit),
// which tools/daodb.py names_agree (regex \?\d+\?\?) does not fold to
// Class::Func::var. Checker gap, not a naming issue; best.cpp is byte-exact.
// Shape that matched: find(FindResult* out, const K* key) as a void member,
// FindResult {int head; int node; bool found;}, volatile reads of head and node
// as in FindId 0x005067A0, return (char*)node + 0xc, static std::wstring
// s_emptyName local.
namespace std
{
struct wstring
{
    int pad0[7];
    wstring();
    wstring(const wstring &);
    ~wstring();
};
} // namespace std

#include "Multithreading/ScopedLock.h"

void __cdecl _invalid_parameter_noinfo();

struct FindResult
{
    int head;
    int node;
    bool found;
};

namespace stdext
{
template <class K, class V> struct hash_map
{
    int pad[4];
    void find(FindResult *out, const K *key);
};
} // namespace stdext

struct StringMap
{
    int pad[3];
    StringMap(int pred);
    ~StringMap();
};

namespace Graphics
{
struct MaterialParameterNames : StringMap
{
    int pad1[15];
    stdext::hash_map<unsigned int, std::wstring> ids;
    static Multithreading::Mutex s_mutex;
    void *GetName(unsigned int id);
};
} // namespace Graphics

__forceinline void *GetFoundName(FindResult &r)
{
    int head = *(volatile int *)&r.head;
    if (head == 0)
    {
        _invalid_parameter_noinfo();
    }
    int node = *(volatile int *)&r.node;
    if (node == *(int *)(head + 4))
    {
        _invalid_parameter_noinfo();
    }
    return (char *)node + 0xc;
}

// FUNCTION: 0x00506870
void *Graphics::MaterialParameterNames::GetName(unsigned int id)
{
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    FindResult r;
    ids.find(&r, &id);
    if (r.found)
    {
        return GetFoundName(r);
    }
    static std::wstring s_emptyName;
    return &s_emptyName;
}

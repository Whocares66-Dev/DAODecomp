#include "ScriptVariableNames/Entry.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end_;
    static T s_default;
    void push_back(const T& value);
    void resize(unsigned int n);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& Get(unsigned int i) { if (i < size()) return (*this)[i]; return s_default; }
};
}
void* __cdecl operator_new(unsigned int size);
class NameEntryPool {
public:
    std::vector<void*> nodes;
    std::vector<ScriptVariableNames::Entry*> slots;
    bool Grow(unsigned int n);
};
// FUNCTION: 0x004E8060
bool NameEntryPool::Grow(unsigned int n)
{
    if (n <= 1) n = 1;
    // Pool storage uses 0x2c-byte slots, including space beyond Entry.
    ScriptVariableNames::Entry* p = (ScriptVariableNames::Entry*)operator_new(n * 0x2c);
    if (!p) return false;
    nodes.push_back(p);
    unsigned int used = slots.size();
    slots.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, p = (ScriptVariableNames::Entry*)((char*)p + 0x2c))
        slots.Get(used + i) = p;
    return true;
}





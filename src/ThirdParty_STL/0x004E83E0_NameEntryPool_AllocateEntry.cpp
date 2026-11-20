#include <new>
namespace std { class wstring { public: int pad[7]; wstring(); ~wstring(); }; }
namespace ScriptVariableNames { class Entry { public: char pad0[0xC]; std::wstring name; }; }
class NameEntryPool { public: void* Allocate(); ScriptVariableNames::Entry* AllocateEntry(); };
// FUNCTION: 0x004E83E0
ScriptVariableNames::Entry* NameEntryPool::AllocateEntry() {
    void* p = Allocate();
    if (p) new (p) ScriptVariableNames::Entry;
    return (ScriptVariableNames::Entry*)p;
}

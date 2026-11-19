// best attempt, score 4 (0 = match), Claude Haiku: NAME: 0x005D0AB0 Core::MapFindValue<int,?> cannot be right because call site sets ecx=this+0x58 before the call (member of the map object at GUISystem+0x58), so it is a member function; a free function in namespace Core cannot take this. Candidate has 0 bytes differing; only the reference name check fails (declared as Core::Map<int,int>::MapFindValue). Scene body: return *scenes.MapFindValue(&key) with int key by value, thiscall, ret 4.
// Candidate for 0x00523FD0 GUI::GUISystem::Scene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Core {
    template<class K, class V>
    class Map {
    public:
        V* MapFindValue(const K* key);
    };
}

namespace GUI {
    class GUISystem {
    public:
        int pad0[0x58 / 4];
        Core::Map<int, int> scenes;
        int Scene(int key);
    };
}

// FUNCTION: 0x00523FD0
int GUI::GUISystem::Scene(int key)
{
    return *scenes.MapFindValue(&key);
}

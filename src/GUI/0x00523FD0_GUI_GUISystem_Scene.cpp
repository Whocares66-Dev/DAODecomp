namespace Core {
    template<class K, class V>
    class Map {
    public:
        V* FindValue(const K* key);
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
    return *scenes.FindValue(&key);
}

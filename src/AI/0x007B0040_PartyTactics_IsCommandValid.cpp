namespace std {
template<class T>
class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Core {
class Core {
public:
    template<class T> bool VectorContains(T* value);
};
}

struct ItemId {
    unsigned int v;
};

class PartyTactics {
public:
    static bool __cdecl ListCommands(unsigned int creature, int target, int conditionBase, void* out);
    static bool __cdecl ListAbilities(unsigned int creature, int target, int conditionBase, void* out);
    static int __cdecl ListItems(int target, void* out);
    static bool __cdecl IsCommandValid(unsigned int creature, int target, int conditionBase, unsigned int command, unsigned int param, unsigned int item);
};

// FUNCTION: 0x007B0040
bool __cdecl PartyTactics::IsCommandValid(unsigned int creature, int target, int conditionBase, unsigned int command, unsigned int param, unsigned int item)
{
    bool result = false;
    std::vector<unsigned int> commands(0);
    ListCommands(creature, target, conditionBase, &commands);
    if (((Core::Core*)&commands)->VectorContains<unsigned int>(&command)) {
        result = true;
    } else if (command == 4) {
        std::vector<unsigned int> abilities(0);
        ListAbilities(creature, target, conditionBase, &abilities);
        if (((Core::Core*)&abilities)->VectorContains<unsigned int>(&param)) {
            result = true;
        }
    } else if (command == 7 && item != 0xffffffff) {
        std::vector<ItemId> items(0);
        ListItems(target, &items);
        ItemId p;
        p.v = param;
        if (((Core::Core*)&items)->VectorContains<ItemId>(&p)) {
            result = true;
        }
    }
    return result;
}

#include <windows.h>

struct TreeHead {
    TreeHead* left;
    TreeHead* parent;
    TreeHead* right;
    char pad[0x15 - 0x0C];
    unsigned char isNil;
};

namespace std {
struct _Tree {
    TreeHead* _Buynode();
};
}

struct TeamMap : public std::_Tree {
    int unk0;
    TreeHead* head;
    int size;
    int unkC;
    int unk10;
    TeamMap() {
        head = _Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        unk10 = 0;
    }
};

struct MapPair {
    int first;
    TeamMap* second;
    MapPair(int f, TeamMap* s) : first(f), second(s) {}
};

struct InsertResult {
    void* iter;
    bool ok;
    int unk;
};

template<class K, class V>
struct Map {
    int pad[3];
    V* FindValue(K* key);
    void FUN_00A5F4B0(InsertResult* out, const MapPair& pair);
};

class CCArea {
public:
    char pad0[0x218];
    Map<int, TeamMap*> teamMaps;
    TeamMap* GetTeamMapForType(int object_type);
};

// FUNCTION: 0x006863C0
TeamMap* CCArea::GetTeamMapForType(int object_type)
{
    TeamMap* found = *teamMaps.FindValue(&object_type);
    if (found != 0) {
        return found;
    }
    TeamMap* value = new TeamMap();
    InsertResult r;
    teamMaps.FUN_00A5F4B0(&r, MapPair(object_type, value));
    return value;
}

namespace Core {
    struct Map {
        void* FindValue(int* key);
    };
}

namespace Pathfinding {
    class AreaGridMap : public Core::Map {
    public:
        int Find(int key);
        int pad0;
        void* head;
        int unk8;
        int unkC;
        int unk10;
    };
}

// FUNCTION: 0x00A486A0
int Pathfinding::AreaGridMap::Find(int key)
{
    int* p = (int*)FindValue(&key);
    return *p;
}

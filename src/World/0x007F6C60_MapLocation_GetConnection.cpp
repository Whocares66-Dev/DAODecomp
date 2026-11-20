struct MapLocationConnection {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};

namespace ECBase {
template <class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;
    void* operator[](unsigned int index);
    __forceinline unsigned int Count() {
        T* f = first;
        if (f == 0)
            return 0;
        return ((int)last - (int)f) >> 4;
    }
};
}

class MapLocation {
public:
    char pad0[0x1bc];
    ECBase::ECDynArray<MapLocationConnection> connections;
    bool GetConnection(unsigned int index, void* outConnection);
};

// FUNCTION: 0x007F6C60
bool MapLocation::GetConnection(unsigned int index, void* outConnection)
{
    bool result = false;
    if (outConnection != 0) {
        if (index < connections.Count()) {
            MapLocationConnection* c = (MapLocationConnection*)connections[index];
            ((MapLocationConnection*)outConnection)->unk4 = c->unk4;
            ((MapLocationConnection*)outConnection)->unk8 = c->unk8;
            ((MapLocationConnection*)outConnection)->unkC = c->unkC;
            result = true;
        }
    }
    return result;
}

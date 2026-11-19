namespace SmartData {
template <class T>
class Attribute {
public:
    T Get();
    int pad[4];
};
}

class MapObject {
public:
    int pad0;
    SmartData::Attribute<unsigned int> field_0x4;
};

class ScriptBackend {
public:
    void ForScript_SetWorldMapPrimary(unsigned int id);
    void ForScript_SetWorldMapSecondary(unsigned int id);
};

class WorldMap {
public:
    char pad0[0x68];
    SmartData::Attribute<MapObject*> primaryMap;
    SmartData::Attribute<MapObject*> secondaryMap;
    void SwapMaps();
};

// FUNCTION: 0x00700E00
void WorldMap::SwapMaps()
{
    if (primaryMap.Get() != 0) {
        if (secondaryMap.Get() != 0) {
            unsigned int a = primaryMap.Get()->field_0x4.Get();
            unsigned int b = secondaryMap.Get()->field_0x4.Get();
            ((ScriptBackend*)this)->ForScript_SetWorldMapPrimary(b);
            ((ScriptBackend*)this)->ForScript_SetWorldMapSecondary(a);
        }
    }
}

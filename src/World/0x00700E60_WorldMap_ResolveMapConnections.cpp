class MapObject { public: void ResolveRouteConnections(); };
namespace ECBase {
template<class T> struct ECDynArray {
    int pad0;
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const {
        if (first == 0) return 0;
        return (unsigned int)(last - first);
    }
};
}
class WorldMap {
public:
    int pad0[0x58 / 4];
    ECBase::ECDynArray<MapObject*> maps;
    void ResolveMapConnections();
};
// FUNCTION: 0x00700E60
void WorldMap::ResolveMapConnections() {
    for (unsigned int i = 0; i < maps.size(); ++i) {
        MapObject** p = (i < maps.size()) ? &maps.first[i] : &ECBase::ECDynArray<MapObject*>::s_default;
        (*p)->ResolveRouteConnections();
    }
}

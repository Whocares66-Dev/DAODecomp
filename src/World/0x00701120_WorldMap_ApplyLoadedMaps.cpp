namespace SmartData {
template<class T> class Attribute {
public:
 int unk0, unk4, unk8, unkC;
 T Get();
};
}
class MapObject {
public:
 int unk0;
 SmartData::Attribute<unsigned int> field4;
 void RegisterObjects();
};
namespace ECBase {
template<class T> class ECDynArray {
public:
 T* first;
 T* last;
 T* end;
 static T s_default;
 unsigned size() const { if (!first) return 0; return (unsigned)(last-first); }
 T& operator[](unsigned i) { if (i < size()) return first[i]; return s_default; }
};
}
class WorldMap {
public:
 int pad0[0x5c/4];
 ECBase::ECDynArray<MapObject*> maps;
 SmartData::Attribute<MapObject*> primaryMap;
 SmartData::Attribute<MapObject*> secondaryMap;
 void ForScript_SetWorldMapPrimary(unsigned int);
 void ForScript_SetWorldMapSecondary(int);
 void ApplyLoadedMaps();
};
// FUNCTION: 0x00701120
void WorldMap::ApplyLoadedMaps() {
 for (unsigned i=0; i < maps.size(); ++i) {
  MapObject** p = (i < maps.size()) ? &maps.first[i] : &ECBase::ECDynArray<MapObject*>::s_default;
  (*p)->RegisterObjects();
 }
 if (primaryMap.Get()) ForScript_SetWorldMapPrimary(primaryMap.Get()->field4.Get());
 if (secondaryMap.Get()) ForScript_SetWorldMapSecondary(secondaryMap.Get()->field4.Get());
}





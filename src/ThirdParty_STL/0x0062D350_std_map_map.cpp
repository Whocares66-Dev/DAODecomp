#include <map>

struct QuickslotEntry;

// CreatureAbilities constructs five 0x14-byte Map<int,QuickslotEntry*> objects
// through __ehvec_ctor. The engine Map adds its default key/value after std::map.
// The callback is the compiler's default-argument constructor closure.
template<class K, class V>
class Map : public std::map<K, V> {
    K defaultKey;
    V defaultValue;
public:
    Map(V value = V()) : defaultValue(value) {}
};

// FUNCTION: 0x0062D350 Map<int,QuickslotEntry*>::`default constructor closure'
template class Map<int, QuickslotEntry*>;

extern void ConsumeMaps(Map<int, QuickslotEntry*>* maps);
void ConstructMaps()
{
    Map<int, QuickslotEntry*> maps[5];
    ConsumeMaps(maps);
}

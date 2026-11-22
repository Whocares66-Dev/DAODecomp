#include <xtree>
namespace std {
template<class K, class V, class Compare, class Alloc, bool Multi>
class _Tmap_traits : public _Container_base {
public:
 typedef K key_type; typedef pair<const K,V> value_type; typedef Compare key_compare;
 class value_compare; typedef Alloc allocator_type; typedef value_type* _ITptr; typedef value_type& _IReft;
 enum { _Multi = Multi }; Compare comp;
};
template<class K,class V> class map : public _Tree<_Tmap_traits<K,V,less<K>,allocator<pair<const K,V> >,false> > {};
}
struct QuickslotEntry;
template<class K,class V> class Map {
public:
 std::map<K,V> map; K defaultKey; V defaultValue;
 struct Iterator { typename std::map<K,V>::const_iterator it; bool valid; };
 __forceinline const K& Key(const Iterator& cursor) const { if(cursor.valid) return cursor.it->first; return defaultKey; }
};
class CreatureAbilities {
public:
 int pad0[0x14c/4];
 Map<int,QuickslotEntry*> quickbars[5];
 int activeQuickbar;
 int NextFreeQuickslot(int from);
};
// FUNCTION: 0x0062AD80
int CreatureAbilities::NextFreeQuickslot(int from)
{
 Map<int,QuickslotEntry*>& bar = quickbars[activeQuickbar];
 Map<int,QuickslotEntry*>::Iterator cursor;
 if (bar.map.empty()) cursor.valid = false;
 else {
  cursor.it = bar.map.begin(); cursor.valid = true;
  if (bar.Key(cursor) > from) return from;
 }
 int last = 0;
 while (cursor.valid) {
  last = bar.Key(cursor);
  Map<int,QuickslotEntry*>::Iterator previous; previous.it = cursor.it; previous.valid = cursor.valid;
  ++cursor.it;
  if (cursor.it == bar.map.end() || !cursor.valid) break;
  if (bar.Key(cursor) - bar.Key(previous) > 1 && from < bar.Key(cursor)) {
   if (bar.Key(previous) + 1 > from) return bar.Key(previous) + 1;
   return from;
  }
 }
 if (last + 1 > from) return last + 1;
 return from;
}




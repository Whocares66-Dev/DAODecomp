#include <vector>
#include <list>
#include <string>
#include <utility>
#include <algorithm>
#include <hash_set>
namespace Core {
template<class T> class IndexedList {
public:
 int unk0;
 std::list<T> _List;
 typedef typename stdext::hash_set<T>::_Myvec_value_type Position;
 std::vector<Position> _Vec;
 int unk20, unk24;
 void CopyFrom(const IndexedList& source);
};
}
typedef std::pair<unsigned int, std::wstring> Element;
// FUNCTION: 0x0056A470
void Core::IndexedList<Element>::CopyFrom(const Core::IndexedList<Element>& source) {
 _Vec.resize(source._Vec.size(), _List.end());
 unk20 = source.unk20;
 unk24 = source.unk24;
 _List.clear();
 try {
  _List.insert(_List.end(), source._List.begin(), source._List.end());
 } catch (...) {
  _List.clear();
  std::fill(_Vec.begin(), _Vec.end(), _List.end());
  throw;
 }
 std::list<Element>::iterator dst = _List.begin();
 std::list<Element>::const_iterator src = source._List.begin();
 for (unsigned int i = 0; i < _Vec.size();) {
  if (source._Vec[i] == src) {
   _Vec[i] = dst;
   ++i;
  } else {
   ++dst;
   ++src;
  }
 }
}


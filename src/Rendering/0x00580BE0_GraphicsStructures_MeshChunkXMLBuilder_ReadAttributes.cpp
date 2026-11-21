#include <windows.h>
namespace std {
struct wstring {
 wchar_t buf[8]; int size; int res; int extra;
 wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&);
};
}
namespace ECBase { struct ECString { std::wstring text; __forceinline ECString(const wchar_t* s):text(s){} __forceinline operator const std::wstring&() const { return text; } }; }
void _invalid_parameter_noinfo();

namespace std {
template<class K, class V> struct pair { K first; V second; };
template<class T> class list {
public:
 struct iterator {
  const list* owner; void* node;
  iterator(void* n, const list* p) : node(n), owner(p) {}
  bool operator==(const iterator& rhs) const {
   if (!owner || owner != rhs.owner) _invalid_parameter_noinfo();
   return node == rhs.node;
  }
  bool operator!=(const iterator& rhs) const { return !(*this == rhs); }
 };
 int allocator; void* head; int count;
 bool empty() const { return count == 0; }
 iterator end() { return iterator(head, this); }
};
}
namespace stdext {
template<class K, class V> class hash_map {
public:
 typedef std::list<std::pair<const K, V> > List;
 typedef typename List::iterator Iter;
 int unk0; List list;
 Iter lower_bound(const K&);
 V& operator[](const K&);
 __forceinline bool contains(const K& key) {
  if (list.empty()) return false;
  Iter end = list.end(); Iter it = lower_bound(key); if (it != end) return true; return false;
 }
};
}
namespace XMLParser3000 { class XMLNodeBuilder { public: virtual ~XMLNodeBuilder(); virtual void ReadAttributes(void*); }; }
namespace GraphicsStructures {
class XMLBuilder { public: virtual ~XMLBuilder(); virtual void ReadAttributes(const wchar_t**); virtual void Finish(); virtual void vf0C(const std::wstring&); int pad; };
class MeshChunkXMLBuilder : public XMLBuilder, public XMLParser3000::XMLNodeBuilder { public: virtual void ReadAttributes(void*); };
}
// FUNCTION: 0x00580BE0
void GraphicsStructures::MeshChunkXMLBuilder::ReadAttributes(void* attributeMap) {
 stdext::hash_map<std::wstring, std::wstring>& map = *(stdext::hash_map<std::wstring, std::wstring>*)attributeMap;
 std::wstring value;
 bool assigned = map.contains(ECBase::ECString(L"Name")) && (value = map[ECBase::ECString(L"Name")]).res != 0;
 if (assigned) vf0C(value);
}



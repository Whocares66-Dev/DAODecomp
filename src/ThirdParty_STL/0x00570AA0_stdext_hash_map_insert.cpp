namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class T> struct vector { int pad[6]; ~vector(); };
template<class A, class B> struct pair { A first; B second; pair(const A&, const B&); ~pair(); };
}
namespace Math { struct Vector4f { float x,y,z,w; }; }
template<class T> struct StringMap { int pad[21]; ~StringMap(); };
typedef StringMap<std::vector<Math::Vector4f> > Value;
typedef std::pair<std::wstring, Value> Pair;
struct Triple { int x,y,z; };
namespace stdext {
template<class K, class V> struct hash_map {
    int* FUN_005704F0(void*, const std::pair<K,V>&);
    bool insert(const K&, const V&);
};
}
// FUNCTION: 0x00570AA0
bool stdext::hash_map<std::wstring, Value>::insert(const std::wstring& key, const Value& value)
{
    Triple t;
    bool r = *(bool*)((char*)FUN_005704F0(&t, Pair(key, value)) + 8);
    return r;
}

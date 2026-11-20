namespace std {
struct wstring { int a,b,c,d,e,f,g; wstring(const wstring&); ~wstring(); };
template<class A, class B> struct pair { A first; B second; pair(const A& a, const B& b) : first(a), second(b) {} };
template<class K, class V> struct map {
    struct iterator { void* tree; void* node; };
    pair<iterator, bool> insert(const pair<const K,V>&);
    bool insert(const K* key, const V* value);
};
}
namespace EC {
struct RoomBounds {
    float a,b,c,d,e,f;
    std::wstring name;
    RoomBounds(const RoomBounds& o) : a(o.a),b(o.b),c(o.c),d(o.d),e(o.e),f(o.f),name(o.name) {}
};
}
// FUNCTION: 0x005D1100
template<> bool std::map<int, EC::RoomBounds>::insert(const int* key, const EC::RoomBounds* b) {
    return insert(std::pair<const int, EC::RoomBounds>(*key, *b)).second;
}

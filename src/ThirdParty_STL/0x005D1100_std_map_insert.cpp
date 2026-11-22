#include "EC/RoomBounds.h"  // verified class header (tools/adopt.py)
namespace std {
template<class A, class B> struct pair { A first; B second; pair(const A& a, const B& b) : first(a), second(b) {} };
// The verified string declaration lacks the binary's copy-constructor overload.
// Construct the temporary in storage through its existing constructor ABI.
template<> struct pair<const int, EC::RoomBounds> {
    const int first;
    char storage[sizeof(EC::RoomBounds)];
    __forceinline pair(const int& a, const EC::RoomBounds& b) : first(a) {
        EC::RoomBounds* value = reinterpret_cast<EC::RoomBounds*>(storage);
        value->minX = b.minX;
        value->minY = b.minY;
        value->minZ = b.minZ;
        value->maxX = b.maxX;
        value->maxY = b.maxY;
        value->maxZ = b.maxZ;
        value->name.std::wstring::wstring(reinterpret_cast<const wchar_t*>(&b.name));
    }
    __forceinline ~pair() {
        reinterpret_cast<EC::RoomBounds*>(storage)->~RoomBounds();
    }
};
template<class K, class V> struct map {
    struct iterator { void* tree; void* node; };
    pair<iterator, bool> insert(const pair<const K,V>&);
    bool insert(const K* key, const V* value);
};
}
// FUNCTION: 0x005D1100
template<> bool std::map<int, EC::RoomBounds>::insert(const int* key, const EC::RoomBounds* b) {
    return insert(std::pair<const int, EC::RoomBounds>(*key, *b)).second;
}

#include "EC/RoomBounds.h"  // verified class header (tools/adopt.py)
namespace std {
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

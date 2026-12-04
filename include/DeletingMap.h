#pragma once
#include "Map.h"

// The map that deletes its values: the address library's DeletingMap
// (g_guiAbilityRecords, GUISystem::scenes at +0x58, both 0x14 bytes). DeleteAll
// (0x0062B530 <int,?>): delete every value (virtual deleting destructor), then
// clear.
template <class K, class V> class DeletingMap : public Map<K, V>
{
  public:
    void DeleteAll(); // 0x0062B530
};

template <class K, class V> void DeletingMap<K, V>::DeleteAll()
{
    const typename Map<K, V>::Tree &items = this->entries;
    for (typename Map<K, V>::Tree::const_iterator it = items.begin(); it != items.end(); ++it)
    {
        delete it->second;
    }
    this->entries.clear();
}

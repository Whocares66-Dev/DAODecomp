#pragma once
#include "Map.h"

// The map that deletes its values: the address library's DeletingMap
// (g_guiAbilityRecords, GUISystem::scenes at +0x58, both 0x14 bytes). DeleteAll
// (0x0062B530 <int,?>): delete every value (virtual deleting destructor), then
// clear. A while loop: after a for loop VC8 expands one level of the tree's
// _Erase into clear(), and the exe calls it from 0x0062B530.
template <class K, class V> class DeletingMap : public Map<K, V>
{
  public:
    void DeleteAll(); // 0x0062B530
};

template <class K, class V> void DeletingMap<K, V>::DeleteAll()
{
    typename Map<K, V>::Tree::iterator it = this->entries.begin();
    while (it != this->entries.end())
    {
        delete it->second;
        ++it;
    }
    this->entries.clear();
}

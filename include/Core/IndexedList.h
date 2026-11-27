#pragma once
// Core::IndexedList<T>: the engine's list with an index table. The exe has it
// for T = std::pair<unsigned int, ECString> (the address library writes the
// string as std::wstring): copy constructor 0x0056ACE0 and CopyFrom 0x0056A470,
// both `ret 4`, both taking the source by reference. No virtual functions, no
// RTTI. Layout from the copy constructor and CopyFrom:
//   +0x00  a std::list<T> (its head node is built by std::list::_Buynode
//   0x004C5510 at +4, the count at +8; CopyFrom clears it
//          with std::list<...>::clear 0x00406880 and refills it element by
//          element)
//   +0x0C  not touched
//   +0x10  a std::vector<std::pair<int,int> > (first/last/end pointers at
//   +0x14/+0x18/+0x1C, zeroed by the constructor; CopyFrom
//          resizes it to the source's element count (0x004F3670); the elements
//          are 8 bytes)
//   +0x20, +0x24  two dwords copied from the source's +0x20 and +0x24
// Size 0x28 (the last member written is +0x24). Written as a template as the
// library names it; the member names are not in the exe.
#include <list>
#include <vector>
#include <utility>
#include "ECBase/ECString.h"

namespace Core {
template <class T> class IndexedList {
public:
  IndexedList(const IndexedList &source); // 0x0056ACE0 (instantiation for
                                          // std::pair<unsigned int, ECString>)
  void CopyFrom(const IndexedList &source); // 0x0056A470 (same instantiation)

  std::list<T> items;                      // +0x00
  int unk0C;                               // +0x0C
  std::vector<std::pair<int, int> > index; // +0x10
  int unk20;                               // +0x20
  int unk24;                               // +0x24
};
} // namespace Core
typedef char Core__IndexedList_size
    [sizeof(Core::IndexedList<std::pair<unsigned int, ECBase::ECString> >) ==
             0x28
         ? 1
         : -1];

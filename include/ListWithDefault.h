#pragma once

#include <list>
#include <stddef.h>
#include <utility>
#include "ECBase/ECString.h"

typedef std::pair<ECBase::ECString,
                  std::pair<std::list<ECBase::ECString>, ECBase::ECString> >
    ListDefault;

// Out-of-line VC8 STL members called by ListWithDefault (0x0048A880,
// 0x0048A900) and IniFile (0x0048A970).
template <> ListDefault::pair();
template <> std::list<ListDefault>::_Nodeptr std::list<ListDefault>::_Buynode();
template <> void std::list<ListDefault>::clear();

class ListWithDefault {
public:
  ListWithDefault(ListDefault d); // 0x0048A880
  ~ListWithDefault();             // 0x0048A900

  std::list<ListDefault> items; // +0x00
  ListDefault def;              // +0x0C
};

typedef char ListWithDefault_off_items[offsetof(ListWithDefault, items) == 0x00
                                           ? 1
                                           : -1];
typedef char
    ListWithDefault_off_def[offsetof(ListWithDefault, def) == 0x0C ? 1 : -1];
typedef char ListWithDefault_size[sizeof(ListWithDefault) == 0x50 ? 1 : -1];

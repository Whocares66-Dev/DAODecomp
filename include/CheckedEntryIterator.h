#pragma once
// sizeof 0x8 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <vector>
#include <stddef.h>
class ThreatEntry;

class CheckedEntryIterator {
public:
  const std::vector<ThreatEntry> *cont; // +0x0
  ThreatEntry *ptr;                     // +0x4
};
typedef char CheckedEntryIterator_off_cont
    [offsetof(CheckedEntryIterator, cont) == 0x0 ? 1 : -1];
typedef char CheckedEntryIterator_off_ptr
    [offsetof(CheckedEntryIterator, ptr) == 0x4 ? 1 : -1];
typedef char
    CheckedEntryIterator_size[sizeof(CheckedEntryIterator) == 0x8 ? 1 : -1];

#pragma once
// Drafted by tools/gen_headers.py for CCCreatureMember80C: verify and fix;
// every line is from what matched files prove. sizeof 0x44 (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include "Multithreading/Mutex.h"
#include <vector>
#include <stddef.h>

class CCCreatureMember80C {
public:
  ~CCCreatureMember80C(); // 0x006AF790

  char list0[16];                // +0x0
  std::vector<void *> list10;    // +0x10
  int unk20;                     // +0x20
  Multithreading::Mutex mutex24; // +0x24
};
typedef char CCCreatureMember80C_off_list0
    [offsetof(CCCreatureMember80C, list0) == 0x0 ? 1 : -1];
typedef char CCCreatureMember80C_off_list10
    [offsetof(CCCreatureMember80C, list10) == 0x10 ? 1 : -1];
typedef char CCCreatureMember80C_off_unk20
    [offsetof(CCCreatureMember80C, unk20) == 0x20 ? 1 : -1];
typedef char CCCreatureMember80C_off_mutex24
    [offsetof(CCCreatureMember80C, mutex24) == 0x24 ? 1 : -1];
typedef char
    CCCreatureMember80C_size[sizeof(CCCreatureMember80C) == 0x44 ? 1 : -1];

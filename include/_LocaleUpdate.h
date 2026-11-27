#pragma once
// _LocaleUpdate: the C runtime's per-call locale holder (statically linked CRT,
// constructor 0x008E18C1). No virtual functions, no RTTI. The constructor takes
// a _locale_t: when it is null, it reads the thread's data block (_getptd,
// 0x008EE2B8), takes the locale pointers from it (+0x6C and +0x68), re-fetches
// them if the thread has its own copy flagged (0x008EB878, 0x008EF973) and
// marks the block as updated (bit 2 of +0x70) remembering it did in the byte at
// +0xC; otherwise it copies the pointers from the argument (+0 and +4 of the
// _locale_t). Members, all written by the constructor: +0 locinfo, +4 mbcinfo,
// +8 the thread data block
// (_ptiddata, an internal CRT type kept opaque here), +0xC the "updated" flag.
// The destructor is inline (not in the exe's function list), so the size past
// +0xD is not proven.
#include <stddef.h>
#include <crtdefs.h>

struct _tiddata;

class _LocaleUpdate {
public:
  _LocaleUpdate(_locale_t plocinfo); // 0x008E18C1

  pthreadlocinfo locinfo; // +0x00
  pthreadmbcinfo mbcinfo; // +0x04
  _tiddata *ptd;          // +0x08
  bool updated;           // +0x0C
};
typedef char
    _LocaleUpdate_off_locinfo[offsetof(_LocaleUpdate, locinfo) == 0x0 ? 1 : -1];
typedef char
    _LocaleUpdate_off_mbcinfo[offsetof(_LocaleUpdate, mbcinfo) == 0x4 ? 1 : -1];
typedef char
    _LocaleUpdate_off_ptd[offsetof(_LocaleUpdate, ptd) == 0x8 ? 1 : -1];
typedef char
    _LocaleUpdate_off_updated[offsetof(_LocaleUpdate, updated) == 0xC ? 1 : -1];

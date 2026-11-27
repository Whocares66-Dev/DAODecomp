#pragma once
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class CClientExoApp;
class CNetLayerInternal;

class CNetLayerData {
public:
  int unk0;                    // +0x0
  CClientExoApp *owner;        // +0x4
  CNetLayerInternal *internal; // +0x8
};
typedef char
    CNetLayerData_off_unk0[offsetof(CNetLayerData, unk0) == 0x0 ? 1 : -1];
typedef char
    CNetLayerData_off_owner[offsetof(CNetLayerData, owner) == 0x4 ? 1 : -1];
typedef char CNetLayerData_off_internal[offsetof(CNetLayerData, internal) == 0x8
                                            ? 1
                                            : -1];
typedef char CNetLayerData_size[sizeof(CNetLayerData) == 0xC ? 1 : -1];

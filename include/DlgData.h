#pragma once
// sizeof 0x8 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class DlgData
{
  public:
    void *data;        // +0x0
    unsigned int size; // +0x4
};
typedef char DlgData_off_data[offsetof(DlgData, data) == 0x0 ? 1 : -1];
typedef char DlgData_off_size[offsetof(DlgData, size) == 0x4 ? 1 : -1];
typedef char DlgData_size[sizeof(DlgData) == 0x8 ? 1 : -1];

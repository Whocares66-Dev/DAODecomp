#pragma once
// Drafted by tools/gen_headers.py for TintFile: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <string>
#include <stddef.h>
class TintBlock;

class TintFile {
public:
    static std::wstring __cdecl GetFileNameFromGdaRow(int row, int table);  // 0x00748860
    bool Load(TintBlock* block, std::wstring* name);  // 0x00749600
    bool LoadFromGdaRow(volatile uintptr_t blockAddress, int row, int tableId);  // 0x007498F0
    bool LoadFromGdaRowAndMerge(void* out, int row, int tableId, void (TintFile::*mergeFn)(void*, TintBlock*));  // 0x007499B0
    static bool __stdcall LoadMaterialTypeTint(void* out, int row);  // 0x00749AE0
    static bool __stdcall LoadTintOverride(void* out, int row);  // 0x00749B10

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
typedef char TintFile_size[sizeof(TintFile) == 0x1 ? 1 : -1];

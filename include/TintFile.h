#pragma once
// TintFile: the address library files these six functions under it. All but GetFileNameFromGdaRow take `this` in ecx and
// never read through it, but pass it on unchanged (0x00749B40 CAppearance::LoadSkinTint calls 0x007499B0 with its own ecx;
// 0x00749BE0 CAppearance::LoadSlotTints calls 0x00749AE0 / 0x00749B10 the same way). The callers' `this` is a CAppearance
// (it also holds the TintBlock at +0x6C), so TintFile has no data of its own that the exe proves: size unknown, no size assert.
#include "ECBase/ECString.h"
#include "TintBlock.h"

class TintFile {
public:
    static ECBase::ECString __cdecl GetFileNameFromGdaRow(int row, int table);  // 0x00748860: hidden result pointer, cdecl, 2 stack args
    bool Load(TintBlock* block, ECBase::ECString* name);                          // 0x00749600, ret 8
    bool LoadFromGdaRow(TintBlock* block, int row, int table);                    // 0x007498F0, ret 0xC
    // 0x007499B0, ret 0x10: calls merge with ecx = this and stack (out, block); the targets (0x007488F0, 0x007481A0) ignore ecx.
    bool LoadFromGdaRowAndMerge(void* out, int row, int table, void (TintFile::*merge)(void*, TintBlock*));
    bool LoadMaterialTypeTint(void* out, int row);                                // 0x00749AE0, ret 8: row 0 returns true; table 0x59
    bool LoadTintOverride(void* out, int row);                                    // 0x00749B10, ret 8: row 0 returns true; table 0x57
};

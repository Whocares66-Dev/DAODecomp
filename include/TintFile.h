#pragma once
// TintFile: the address library files these six functions under it. All but
// GetFileNameFromGdaRow take `this` in ecx and never read through it, but pass
// it on unchanged (0x00749B40 CAppearance::LoadSkinTint calls 0x007499B0 with
// its own ecx; 0x00749BE0 CAppearance::LoadSlotTints calls 0x00749AE0 /
// 0x00749B10 the same way). The callers' `this` is a CAppearance (it also holds
// the TintBlock at +0x6C), so TintFile has no data of its own that the exe
// proves: size unknown, no size assert.
#include "ECBase/ECString.h"
#include "TintBlock.h"

class TintFile
{
  public:
    static ECBase::ECString __cdecl GetFileNameFromGdaRow(
        int row,
        int table);                                      // 0x00748860: hidden result pointer, cdecl, 2 stack args
    bool Load(TintBlock *block, ECBase::ECString *name); // 0x00749600, ret 8
    bool LoadFromGdaRow(TintBlock *block, int row,
                        int table); // 0x007498F0, ret 0xC
    // The merge receives the current TintFile in ECX and the two blocks on the
    // stack.
    typedef void(__thiscall *Merge)(TintFile *, TintBlock *, TintBlock *);
    bool LoadFromGdaRowAndMerge(TintBlock *out, int row, int table,
                                Merge merge);           // 0x007499B0
    bool LoadMaterialTypeTint(TintBlock *out, int row); // 0x00749AE0
    bool LoadTintOverride(TintBlock *out, int row);     // 0x00749B10
};

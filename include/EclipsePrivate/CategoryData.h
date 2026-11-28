#pragma once
// One FMOD event category's settings, kept by name in g_audioCategoryTable
// (0x00C3251C, a WStringMap<CategoryData*>: SetCategory 0x005C3A80 finds in it
// with WStringMap<?>::Find 0x00A5E9F0 and reads its default at +0x28,
// 0x00C32544). Size 0x30 (operator new in CContentRenderer_FMOD::AddCategory
// 0x005C4980). Fields from SetCategory, AddCategory and GetCategoryDebugText
// 0x005C3130:
// - volume +0x1C, the category's own volume;
// - duckVolume +0x20, lowered (never raised) by SetCategory's gain;
// - pitch +0x24, set by SetCategory's volume argument (the name follows the
// address library's argument order);
// - duckPitch +0x28, the larger absolute pitch offset;
// - children +0x2C, the sub-categories by name, each changed along with its
// parent.
#include "ECBase/ECString.h"
#include "WStringMap.h"

namespace EclipsePrivate
{
struct CategoryData
{
    ECBase::ECString name;                // +0x00
    float volume;                         // +0x1C
    float duckVolume;                     // +0x20
    float pitch;                          // +0x24
    float duckPitch;                      // +0x28
    WStringMap<CategoryData *> *children; // +0x2C
};
typedef char CategoryData_size_check[sizeof(CategoryData) == 0x30 ? 1 : -1];
} // namespace EclipsePrivate

extern WStringMap<EclipsePrivate::CategoryData *> g_audioCategoryTable;

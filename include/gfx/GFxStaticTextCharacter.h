#ifndef INC_GFXSTATICTEXTCHARACTER_H
#define INC_GFXSTATICTEXTCHARACTER_H

#include "GFxCharacter.h"
#include "Text/GFxTextLineBuffer.h"
#include "GFxFilterDesc.h"

class GFxStaticTextCharacterDef;

// GFxStaticTextCharacter: RTTI bases GFxGenericCharacter -> GFxCharacter (COL
// 0x00B881CC). Size 0x164: operator new (push 0x164) at 0x00943CF1 before the
// constructor 0x00943490. vftables: +0x00 0x00B4BF2C, +0x10 0x00B4BF1C (the
// constructor stores both after the GFxGenericCharacter constructor
// 0x0097BE70). It adds no virtual slots over GFxCharacter's.
class GFxStaticTextCharacter : public GFxGenericCharacter {
public:
  GFxTextLineBuffer TextGlyphRecords; // +0x70 (size 0xCC)
  UInt8 Flags;                        // +0x13C (+3B padding)
  GFxTextFilter Filter;               // +0x140 (size 0x24)

  GFxStaticTextCharacter(GFxStaticTextCharacterDef *pdef,
                         GFxMovieDefImpl *pbindingDefImpl,
                         GFxASCharacter *pparent,
                         GFxResourceId id); // 0x00943490

  virtual void SetFilters(const GFxTextFilter &f); // 0x00943AE0
  virtual void AdvanceFrame(bool nextFrame,
                            Float framePos = 0.0f); // 0x00943AB0
  virtual void Display(GFxDisplayContext &context,
                       StackData stackData); // 0x00943B80
};

typedef char GFxStaticTextCharacter_size[sizeof(GFxStaticTextCharacter) == 0x164
                                             ? 1
                                             : -1];

#endif

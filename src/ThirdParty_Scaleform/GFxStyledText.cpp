#include "../../include/GFxStyledText.h"

// Clears the text and releases its owned storage and references.
// FUNCTION: 0x0098D3A0
GFxStyledText::~GFxStyledText() throw() { FUN_0098C2B0(); }

// Initializes styled text and its default formats.
// FUNCTION: 0x0098D410
GFxStyledText::GFxStyledText(Ref* p) throw() {
 if (p) p->unk8->AddRef(p);
 unk10.p=p; b.p=0; b.pad[0]=0; b.pad[1]=0; unk20.p=0; unk24.p=0; _ReadWriteBarrier(); unk28=0;
 { GFxTextParagraphFormat fmt; GFxTextParagraphFormat* q=((GFxTextParagraphFormat* (__thiscall *)(void*, GFxTextParagraphFormat*))FUN_0098B850)(p, &fmt); if (unk20.p) ((Ref*)unk20.p)->unk8->Release(unk20.p,0); unk20.p=q; }
 { GFxTextFormat fmt; GFxTextFormat* q=((GFxTextFormat* (__thiscall *)(void*, GFxTextFormat*))FUN_0098B7D0)(p, &fmt); if (unk24.p) ((Ref*)unk24.p)->unk8->Release(unk24.p,0); unk24.p=q; }
}

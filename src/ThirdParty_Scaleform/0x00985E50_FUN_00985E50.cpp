// Supply the setter declaration alongside the header's other nonvirtual method.
#define FUN_0098C2B0() FUN_0098C2B0(); void FUN_00985E50(GFxTextParagraphFormat*)
#include "GFxStyledText.h"  // verified class header (tools/adopt.py)
#undef FUN_0098C2B0
// The caller at 0x009915A0 uses this setter on its GFxStyledText document.
// Replaces the referenced object, retaining the new one and releasing the old one.
// FUNCTION: 0x00985E50
void GFxStyledText::FUN_00985E50(GFxTextParagraphFormat* value) {
    if (value) reinterpret_cast<Ops*>(value->unk8)->AddRef(value);
    if (unk20.p) reinterpret_cast<Ops*>(unk20.p->unk8)->Release(unk20.p, 0);
    unk20.p = value;
}

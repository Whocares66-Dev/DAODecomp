#include "../../include/GFxMovieDataDefFileKeyData.h"

// From src/ThirdParty_Scaleform/0x009178E0_FUN_009178E0.cpp
// FUNCTION: 0x009178E0
GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData(char* s, int a, int b, RefObject* p, RefObject* q, RefObject* r) throw() {
 *(RefObject* volatile*)&unk14 = 0; *(RefObject* volatile*)&unk20 = 0; *(RefObject* volatile*)&unk24 = 0;
 SetRefCountMode(1);
 key.FUN_0090F6E0(s);
 unk18 = a; unk1C = b;
 if (p) p->ops->add(p);
 if (unk14) unk14->ops->release(unk14, 0);
 unk14 = p;
 if (q) q->ops->add(q);
 if (unk20) unk20->ops->release(unk20, 0);
 unk20 = q;
 if (r) r->ops->add(r);
 if (unk24) unk24->ops->release(unk24, 0);
 unk24 = r;
}


typedef void (__fastcall *ReleaseFn)(void*, int);
struct RefVTable { void* unk0; ReleaseFn unk4; };
struct RefObject { int unk0; int unk4; RefVTable* unk8; };
struct RefFields { RefObject* unk0; int unk4; RefObject* unk8; RefObject* unkC; RefObject* unk10; RefObject* unk14; RefObject* unk18; };
// Releases the six referenced objects in reverse member order.
// FUNCTION: 0x009D6830
void __fastcall FUN_009D6830(RefFields* p) {
 { RefObject* q = p->unk18; if (q) q->unk8->unk4(q, 0); }
 { RefObject* q = p->unk14; if (q) q->unk8->unk4(q, 0); }
 { RefObject* q = p->unk10; if (q) q->unk8->unk4(q, 0); }
 { RefObject* q = p->unkC; if (q) q->unk8->unk4(q, 0); }
 { RefObject* q = p->unk8; if (q) q->unk8->unk4(q, 0); }
 { RefObject* q = p->unk0; if (q) q->unk8->unk4(q, 0); }
}



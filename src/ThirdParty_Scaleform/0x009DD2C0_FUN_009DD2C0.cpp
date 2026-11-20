struct Entry;
struct Item;
struct FUN_009DD170 { char pad[16]; Entry* Allocate(); };
struct Allocator { char pad[16]; void* Get(); };
struct Rect { unsigned short a,b,c,d; };
struct Entry { char pad[8]; Item* unk08; char pad0c[16]; unsigned short* unk1c; unsigned short unk20,unk22,unk24,unk26; };
struct Item { int unk00; short unk04; char unk06,unk07,unk08,unk09,unk0a,unk0b; Entry* unk0c; int unk10,unk14; Rect unk18; short unk20,unk22; };
struct FUN_009DD2C0 { char pad[0x1c]; FUN_009DD170 unk1c; char pad2c[0x34]; Allocator unk60; Entry* FUN_009DD2C0::Run(unsigned short*, unsigned short, unsigned short); };
// Allocates and initializes an entry and its associated item.
// FUNCTION: 0x009DD2C0
Entry* FUN_009DD2C0::Run(unsigned short* p, unsigned short x, unsigned short y) {
 Entry* e = unk1c.Allocate();
 Item* i = (Item*)unk60.Get();
 e->unk1c=p; e->unk08=i; e->unk20=p[0]; e->unk22=x; e->unk24=y; e->unk26=0;
 i->unk0c=e; i->unk00=0; i->unk04=0; i->unk06=0; i->unk07=0; i->unk08=0; i->unk09=0; i->unk0a=0; i->unk0b=0; i->unk10=0; i->unk14=0;
 Rect r = { e->unk22, p[1], e->unk24, p[2] }; i->unk18=r; i->unk20=0; i->unk22=0; return e;
}

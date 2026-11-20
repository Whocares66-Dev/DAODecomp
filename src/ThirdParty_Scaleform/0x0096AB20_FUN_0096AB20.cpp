struct SpriteSub { void FUN_009DB720(); };
struct GFxSprite { char pad0[0x8f]; unsigned char field_0x8F; char pad90[0x20]; int field_0xB0,field_0xB4; char padB8[0x110]; unsigned char field_0x1C8; void FUN_00966FD0(int,int,int,int); void vfunction26(); };
void __fastcall FUN_00964E90(GFxSprite*);
// FUNCTION: 0x0096AB20
void GFxSprite::vfunction26() { field_0xB4=0; field_0x8F=0; field_0xB0=0; field_0x1C8=(field_0x1C8 & 0xfd)|1; FUN_00966FD0(0,0,0,4); ((SpriteSub*)((char*)this+0xa4))->FUN_009DB720(); FUN_00964E90(this); }

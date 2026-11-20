struct Inner { int pad[0x9ca / 4]; unsigned short pad9c8; unsigned char flag; };
struct Outer { int pad[0x9c / 4]; Inner* inner; };
// FUNCTION: 0x00964E90
void __fastcall FUN_00964E90(Outer* self) { self->inner->flag = 1; }

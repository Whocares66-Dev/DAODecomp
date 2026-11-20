class GFxASCharacter;
struct Data { char pad[0x14]; int unk14; };
struct Arg { Data* data; };
class FUN_0097B320_t {
public:
 int refs;
 void ReleasePair();
 FUN_0097B320_t* FUN_0097B880(Arg*, void*, GFxASCharacter*);
 void FUN_0097B950(Arg*, void*);
};
class GMemory { public: static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
class GFxASCharacter {
public:
 char pad0[0x24]; void* unk24; char pad28[0x50]; FUN_0097B320_t* unk78; char pad7c[0x10]; unsigned short unk8C;
 void FUN_0097DBA0(Arg*);
};
// Updates or creates the character's associated pair.
// FUNCTION: 0x0097DBA0
void GFxASCharacter::FUN_0097DBA0(Arg* arg) {
 if (arg->data->unk14) unk8C &= 0xbfff;
 if (unk78) { unk78->FUN_0097B950(arg, unk24); return; }
 FUN_0097B320_t* p = (FUN_0097B320_t*)GMemory::Alloc(0x10);
 FUN_0097B320_t* q = p ? p->FUN_0097B880(arg, unk24, this) : 0;
 FUN_0097B320_t* old = unk78;
 if (old && --old->refs <= 0) { old->ReleasePair(); GMemory::Free(old); }
 unk78 = q;
}


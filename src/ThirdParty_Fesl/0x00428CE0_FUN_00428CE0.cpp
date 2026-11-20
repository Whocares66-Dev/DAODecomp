struct FeslThing { char pad0[0x18]; int unk18; char pad1[0x0c]; int unk28; void Init(); void Set(const char*, const char*); };
// FUNCTION: 0x00428CE0
void __stdcall FUN_00428CE0(FeslThing* self, const char* a, const char* b, const char* c, const char* d, const char* e) {
 self->Init(); self->unk18=0x55534552; self->unk28=3;
 self->Set("CID",a); self->Set("MAC",b); self->Set("SKU",c); self->Set("LKEY",d); self->Set("NAME",e);
}

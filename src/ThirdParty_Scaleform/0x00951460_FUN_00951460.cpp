namespace GMemory { void __stdcall Free(void*); }
struct RefThing;
struct RefOps { void (__thiscall *add)(RefThing*); void (__fastcall *release)(RefThing*, int); };
struct RefThing {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c(); virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7c(); virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c(); virtual void f90(); virtual void f94(); virtual void f98(); virtual void f9c(); virtual void fa0(); virtual void fa4(); virtual void fa8(); virtual void fac(); virtual void fb0(); virtual void fb4(); virtual void fb8(); virtual void fbc(); virtual void fc0(int, RefThing*, int);
 int unk4; RefOps* unk8; char padC[0x18]; int unk24;
 int* FUN_00419080();
};
struct RefCount { int count; char alive; };
struct LookupResult { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual int f5c(); };
void __cdecl FUN_009BEE80(int, RefThing*, RefThing*);
struct LookupData { char pad0[0xac4]; RefCount* unkAC4; RefThing* unkAC8; LookupResult* FUN_0094E080(int); void FUN_00951460(RefThing*, int); };
// Updates the referenced object and notifies listeners of the change.
// FUNCTION: 0x00951460
void LookupData::FUN_00951460(RefThing* value, int arg) {
 
 if (unkAC8 && !unkAC4->alive) { { RefCount* q = unkAC4; if (q && --q->count == 0) GMemory::Free(q); } unkAC4 = 0; unkAC8 = 0; }
 RefThing* old = unkAC8;
 if (old) { old->unk8->add(old); old->unk8->add(old); old->unk8->release(old, 0); }
 if (old != value) {
  if (old && old->unk24) old->fc0(0, value, arg);
  unkAC8 = value;
{ RefCount* p = value ? (RefCount*)value->FUN_00419080() : 0; if(!value) {{ RefCount* q = unkAC4; if (q && --q->count == 0) GMemory::Free(q); } unkAC4=0;} else {{ RefCount* q = unkAC4; if (q && --q->count == 0) GMemory::Free(q); } unkAC4=p; value->fc0(1,old,arg);} }

  FUN_009BEE80(FUN_0094E080(0)->f5c(), old, value);
 }
 if (old) old->unk8->release(old, 0);
}



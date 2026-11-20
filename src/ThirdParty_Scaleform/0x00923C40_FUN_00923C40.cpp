struct GFxResource { virtual void f0(); virtual void f1(); virtual int GetType(); void Release(); };
struct ResourceSource { int pad[6]; unsigned int id : 16; char pad1[0x2c]; void* text; };
struct ResourceRef { GFxResource* resource; int unk4; };
struct SlotOwner { ResourceRef* FUN_00922F10(ResourceRef*, ResourceSource*); };
struct Log { char pad[8]; struct Ops { void (__thiscall *begin)(Log*); void (__fastcall *end)(Log*, int); }* ops; char padC[8]; char data[1]; };
void __cdecl FUN_0090C4A0(char*, const char*, ...);
struct GFxEditTextCharacter {
 virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29(); virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34(); virtual Log* f35();
 char pad[0x10]; unsigned short id; char pad16[0x82]; ResourceSource* source; char pad9c[4]; SlotOwner* owner;
 GFxResource* FUN_00923C40();
};
// Looks up a font resource and reports an error if its type is wrong.
// FUNCTION: 0x00923C40
GFxResource* GFxEditTextCharacter::FUN_00923C40() {
 if (!source->id) return 0;
 ResourceRef ref;
 owner->FUN_00922F10(&ref, (ResourceSource*)((char*)source + 0x10));
 if ((ref.resource->GetType() & 0xff00) != 0x200) {
  Log* log = f35();
  if (log) {
   log->ops->begin(log);
   FUN_0090C4A0(log->data, "Error: Font id = %d is referring to non-font resource in text field id = %d, def text = '%s'\n", source->id, id, (char*)source->text + 0xc);
   log->ops->end(log, 0);
  }
  if (ref.resource) ref.resource->Release();
  return 0;
 }
 GFxResource* result = ref.resource;
 if (ref.resource) ref.resource->Release();
 return result;
}



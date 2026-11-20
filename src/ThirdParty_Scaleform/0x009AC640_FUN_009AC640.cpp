namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct File;
struct FileVtable2 { void* unk0; void (__fastcall *release)(File*, int); };
struct File {
 virtual void vf0();
 virtual void vf4();
 virtual bool vf8();
 virtual void vfC();
 virtual void vf10();
 virtual void vf14();
 virtual unsigned vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28(void*, unsigned);
 int unk4;
 FileVtable2* unk8;
};
struct Loader { virtual void vf0(); virtual File* vf4(void*); };
struct GFxCSSFileLoaderAndParserImpl {
 int pad[5]; void* unk14; unsigned unk18;
 void FUN_009AC640(void*, Loader*);
};
// Loads a file into the parser's buffer and releases it.
// FUNCTION: 0x009AC640
void GFxCSSFileLoaderAndParserImpl::FUN_009AC640(void* name, Loader* loader) {
 File* file = loader->vf4(name);
 if (file) {
  if (file->vf8()) {
   unk18 = file->vf18();
   if (unk18) {
    unk14 = GMemory::Alloc(unk18);
    file->vf28(unk14, unk18);
   }
  }
  file->unk8->release(file, 0);
 }
}

#include <new>
struct GFxTextEditorKit;
struct Arg { int pad[2]; void (__thiscall **vt)(Arg*) throw(); };
class GRefCountBaseImpl { public: GRefCountBaseImpl(); virtual ~GRefCountBaseImpl() throw() {} int pad[3]; };
class GFxTextEditorKit : public GRefCountBaseImpl {
public:
 GFxTextEditorKit(Arg* p) throw();
 virtual ~GFxTextEditorKit();
 int pad2[0x58/4];
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct GFxEditHost { char pad[0x11c]; GFxTextEditorKit* kit; GFxTextEditorKit* GetKit(); };
struct KitRel { int pad[2]; void (__fastcall **vt)(KitRel*, int); };

// Lazily creates the text editor kit stored at +0x11c.
// FUNCTION: 0x009914D0
GFxTextEditorKit* GFxEditHost::GetKit() {
 if (!kit) {
  GFxTextEditorKit* k;
  int* m = (int*)GMemory::Alloc(0x68);
  if (m) { m[1] = 0x56471e89; m[2] = 0x9fe1234a; k = new (m) GFxTextEditorKit((Arg*)this); }
  else k = 0;
  if (kit) { KitRel* o = (KitRel*)kit; o->vt[1](o, 0); }
  kit = k;
 }
 return kit;
}

#include <string.h>
class GRefCountBaseImpl { public: GRefCountBaseImpl(); virtual ~GRefCountBaseImpl() throw(); };
template<class T> class GRefCountBase : public GRefCountBaseImpl { public: int pad[3]; };
struct GArrayDataBase { int a,b,c; GArrayDataBase() : a(0), b(0), c(0) {} };
class GImageBase { public: int unk10, unk14, unk18, unk1C; void* unk20; unsigned unk24; int unk28; GArrayDataBase unk2C; };
class GImage;
void __fastcall FUN_00419CF0(GImageBase*);
unsigned __stdcall FUN_004193C0(unsigned, unsigned);
unsigned __stdcall FUN_00419970(unsigned, unsigned, unsigned);
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GImage : public GRefCountBase<GImage>, public GImageBase {
public:

 GImage(int, unsigned, unsigned) throw();
 virtual ~GImage();
};
// FUNCTION: 0x00419E60
GImage::GImage(int format, unsigned width, unsigned height) throw() {

 unk1C = FUN_004193C0(format, width);
 unk24 = FUN_00419970(format, width, height);
 unk20 = GMemory::Alloc(unk24);
 if (unk20) {
  unk10 = format; unk14 = width; unk18 = height;
  memset(unk20, 0, unk24);
 } else FUN_00419CF0((GImageBase*)&unk10);
 unk28 = 1;
}





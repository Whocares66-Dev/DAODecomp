#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GImage;
typedef void (__fastcall *GImageReleaseFn)(GImage*, int);
class GImageBase { public: int unk10; unsigned unk14, unk18; int unk1C; unsigned char* unk20; __forceinline unsigned char* Scanline(unsigned y) { return unk20 + unk1C*y; } };
class GImage {
public:
 int unk0, unk4; GImageReleaseFn* unk8; int unkC;

 GImageBase base; int unk24, unk28, unk2C, unk30, unk34;
 GImage(int, unsigned, unsigned) throw();
 void* operator new(unsigned n) throw() { void* p=GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
};
class GFxGlyphRasterCache { public: int pad0[0xb5]; GImage* image; void FUN_009DCFD0(GImage*, int, int, unsigned, unsigned); };
// Copies a rectangle of image rows into a reusable image buffer.
// FUNCTION: 0x009DCFD0
void GFxGlyphRasterCache::FUN_009DCFD0(GImage* src, int x, int y, unsigned width, unsigned height) {
 if (!image || image->base.unk14 < width || image->base.unk18 < height) {
  GImage* p = new GImage(9, width+16, height+16);
  if (image) image->unk8[1](image, 0);
  image = p;
 }
 for (unsigned i=0; i<height; ++i)
  memcpy(image->base.Scanline(i), src->base.Scanline(i+y)+x, width);
}





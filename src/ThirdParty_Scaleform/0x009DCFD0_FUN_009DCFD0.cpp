#include <string.h>
#include "GImage.h"
__forceinline unsigned char* Scanline(GImageBase& image, unsigned y) { return (unsigned char*)image.pData + image.Pitch*y; }
class GFxGlyphRasterCache { public: int pad0[0xb5]; GImage* image; void FUN_009DCFD0(GImage*, int, int, unsigned, unsigned); };
// Copies a rectangle of image rows into a reusable image buffer.
// FUNCTION: 0x009DCFD0
void GFxGlyphRasterCache::FUN_009DCFD0(GImage* src, int x, int y, unsigned width, unsigned height) {
 if (!image || image->Width < width || image->Height < height) {
  GImage* p = new GImage(GImage::Image_A_8, width+16, height+16);
  if (image) image->pRefCountImpl->pRelease(image, 0);
  image = p;
 }
 for (unsigned i=0; i<height; ++i) {

  memcpy(Scanline(*reinterpret_cast<GImageBase*>((char*)image + sizeof(GRefCountBase<GImage>)), i), Scanline(*reinterpret_cast<GImageBase*>((char*)src + sizeof(GRefCountBase<GImage>)), i+y)+x, width);
 }
}






#include <string.h>
#include "GImage.h"
class GFxGlyphRasterCache { public: int pad0[0xb5]; GImage* image; void FUN_009DCFD0(GImage*, int, int, unsigned, unsigned); };
// Copies a rectangle of image rows into a reusable image buffer.
// FUNCTION: 0x009DCFD0
void GFxGlyphRasterCache::FUN_009DCFD0(GImage* src, int x, int y, unsigned width, unsigned height) {
 if (!image || image->Width < width || image->Height < height) {
  GImage* p = new GImage(GImageBase::Image_A_8, width+16, height+16);
  if (image) image->Release();
  image = p;
 }
 for (unsigned i=0; i<height; ++i) {

  memcpy(image->GetScanline(i), src->GetScanline(i+y)+x, width);
 }
}






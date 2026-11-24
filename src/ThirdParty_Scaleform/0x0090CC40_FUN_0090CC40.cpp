#include "gfx/GRefCount.h"
#include "GImage.h"  // verified class header (tools/adopt.py)
class GFxJpegSupport {
public:
 virtual void f0(int);
 virtual GFxJpegSupport* Open(unsigned);
 virtual int f8();
 virtual void fC();
 virtual void Close();
 virtual unsigned Height();
 virtual unsigned Width();
 virtual int Read(void*);
 virtual void f20();
 virtual void f24();
 virtual bool IsError();
 GImage* FUN_0090CC40(unsigned);
};
// Reads JPEG scanlines into a newly allocated image.
// FUNCTION: 0x0090CC40
GImage* GFxJpegSupport::FUN_0090CC40(unsigned arg) {
 GFxJpegSupport* reader = Open(arg);
 if (!reader) return 0;
 GImage* image = 0;
 if (!reader->IsError() && reader->f8()) {
  image = GImage::Create(GImage::Image_ARGB_8888, reader->Width(), reader->Height());
  if (image) {
   unsigned count = image->Width;
   unsigned char* buf = (unsigned char*)GMemory::Alloc(count * 3);
   for (unsigned y = 0; y < reader->Height(); ++y) {
    if (!reader->Read(buf)) { image->pRefCountImpl->pRelease(image, 0); image = 0; break; }
    unsigned char* dst = (unsigned char*)image->pData + image->Pitch * y;
    unsigned char* src = buf;
    for (unsigned x=0; x<count; ++x) { dst[x*4] = src[x*3]; dst[x*4+1] = src[x*3+1]; dst[x*4+2] = src[x*3+2]; dst[x*4+3] = 255; }
   }
   GMemory::Free(buf);
  }
  reader->Close();
 }
 reader->f0(1);
 return image;
}




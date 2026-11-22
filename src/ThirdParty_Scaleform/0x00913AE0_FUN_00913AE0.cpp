// GImage.h omits the pixel writer from the recovered GImageBase declaration.
#define unk2C unk2C; void FUN_00419270(unsigned, unsigned, unsigned)
#include "GImage.h"
#undef unk2C

// Isolate the short refcount declarations in GImageInfo.h. Restore GImage
// for the image-info constructor and fields after the short declaration.
#pragma push_macro("GImage")
#define GImage GImageRefCountView
#define GRefCountBaseImpl GImageInfoRefCountBaseImpl
#define GRefCountBase GImageInfoRefCountBase
#define CreateTexture() CreateTexture(); __pragma(pop_macro("GImage"))
#include "GImageInfo.h"
#undef CreateTexture
#undef GRefCountBase
#undef GRefCountBaseImpl
// Creates a colored image from a character pattern and wraps it in image info.
// FUNCTION: 0x00913AE0
GImageInfo* FUN_00913AE0() {
 GImage* image = new GImage(1,0x39,0x24);
 if (image) {
  int y=0;
  const char* pattern = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaarr#rrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrr##rg##gg##g#ggg###g##ggg#gg#g#g#g#gg#ggggbb#bb#b#b#b#bb#b##bbb#bb#b#b#bb###b##by###y#y#y#yyyy#yyyyyyyyyyyyyyy###yyyyycccccccccccccccccccccccccccccccccccccc";
  for (; y<12; ++y) {
   int x=0;
   do {
    unsigned color=0;
    switch (pattern[y*19+x]) { default: break; case '#': color=0xff000000; break; case 'r': color=0x80ff2020; break; case 'g': color=0x8020ff20; break; case 'b': color=0x802020ff; break; case 'y': color=0x80ffff00; break; case 'a': color=0x80ff00ff; break; case 'c': color=0x8000ffff; break; }
    for(int j=0;j<3;j++) for(int i=0;i<3;i++) image->FUN_00419270(3*x+i,3*y+j,color);
    ++x;
   } while(x<19);
  }
 }
 void* storage = GImage::operator new(sizeof(GImageInfo));
 GImageInfo* info = storage ? ::new(storage) GImageInfo(image,false) : 0;
 if(image) image->unk8->unk4(image,0);
 return info;
}





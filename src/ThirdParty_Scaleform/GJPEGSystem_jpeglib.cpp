#include "gfx/GRefCount.h"
#include "GJPEGSystem_jpeglib.h"

// From src/ThirdParty_Scaleform/0x0090AB50_FUN_0090AB50.cpp
// FUNCTION: 0x0090AB50
GJPEGInputImpl_jpeglib *GJPEGSystem_jpeglib::vfunction3(int a, int b) {
  GJPEGInputImpl_jpeglib *p = (GJPEGInputImpl_jpeglib *)GMemory::Alloc(0x310);
  if (p) {
    return new (p) GJPEGInputImpl_jpeglib(0, a, b);
  }
  return 0;
}

// From src/ThirdParty_Scaleform/0x0090AD00_FUN_0090AD00.cpp
// FUNCTION: 0x0090AD00
GJPEGInputImpl_jpeglib *GJPEGSystem_jpeglib::FUN_0090AD00(GFile *file) {
  if (file && (unsigned char)file->IsValid()) {
    void *p = GMemory::Alloc(0x310);
    if (p)
      return new (p) GJPEGInputImpl_jpeglib(file);
  }
  return 0;
}

// From src/ThirdParty_Scaleform/0x0090AD40_FUN_0090AD40.cpp
// FUNCTION: 0x0090AD40
GJPEGInputImpl_jpeglib *GJPEGSystem_jpeglib::FUN_0090AD40(GFile *file) {
  if (file && (unsigned char)file->IsValid()) {
    void *p = GMemory::Alloc(0x310);
    if (p)
      return new (p) GJPEGInputImpl_jpeglib(0, file);
  }
  return 0;
}

// From src/ThirdParty_Scaleform/0x0090B040_FUN_0090B040.cpp
// FUNCTION: 0x0090B040
GJPEGOutputImpl_jpeglib *GJPEGSystem_jpeglib::FUN_0090B040(GFile *file,
                                                           int width,
                                                           int height,
                                                           int quality) {
  if (file && file->IsWritable()) {
    void *p = GMemory::Alloc(0x1f8);
    if (p)
      return ::new (p)
          GJPEGOutputImpl_jpeglib((int)file, width, height, quality);
  }
  return 0;
}

// From src/ThirdParty_Scaleform/0x0090B090_FUN_0090B090.cpp
// FUNCTION: 0x0090B090
GJPEGOutputImpl_jpeglib *GJPEGSystem_jpeglib::FUN_0090B090(void *stream) {
  if (stream && ((bool(__thiscall *)(void *))(*(void ***)stream)[3])(stream))
    return new GJPEGOutputImpl_jpeglib(stream);
  return 0;
}

GJPEGSystem_jpeglib *MakeGJPEGSystem_jpeglib() {
  return new GJPEGSystem_jpeglib;
}

class GImageBase { public: int format; char pad[0x14]; unsigned levels; void* GetMipLevelData(unsigned, unsigned*, unsigned*, unsigned*); };
unsigned char __fastcall FUN_00419920(unsigned);
// Reorders the color channels of each mip level in place.
// FUNCTION: 0x00419AD0
bool FUN_00419AD0(char* image, unsigned* channels) {

 int format = ((GImageBase*)(image + 0x10))->format;
 if ((format < 10 || format > 12) && (format == 1 || format == 2)) {
  unsigned char r = FUN_00419920(channels[1]);
  unsigned char g = FUN_00419920(channels[2]);
  unsigned char b = FUN_00419920(channels[3]);
  unsigned char a = FUN_00419920(channels[4]);
  for (unsigned level = 0; level < ((GImageBase*)(image + 0x10))->levels; ++level) {
   volatile unsigned width; unsigned height, pitch;
   unsigned char* data = (unsigned char*)((GImageBase*)(image + 0x10))->GetMipLevelData(level, (unsigned*)&width, &height, &pitch);
   if (!data) return false;
   if (height > 0) {
   unsigned char* row = data + 1;
   unsigned rows = height;
   do {
    if (((GImageBase*)(image + 0x10))->format == 2) {
     unsigned char* p = row - 1;
     unsigned bytes = width * 3;
     for (unsigned n = 0; n < bytes; n += 3) {
      unsigned v = ((p[n+2] << 8 | p[n+1]) << 8) | p[n];
      p[n+2] = (unsigned char)(v >> b);
      p[n+1] = (unsigned char)(v >> g);
      p[n] = (unsigned char)(v >> r);
     }
    } else if (((GImageBase*)(image + 0x10))->format == 1) {
     unsigned char* p = row - 1;
     unsigned bytes = width * 4;
     for (unsigned n = 0; n < bytes; n += 4) {
      unsigned v = (((p[n+3] << 8 | p[n+2]) << 8 | p[n+1]) << 8) | p[n];
      p[n+2] = (unsigned char)(v >> b);
      p[n+1] = (unsigned char)(v >> g);
      p[n] = (unsigned char)(v >> r);
      if (*((unsigned char*)channels + 0x14)) p[n+3] = (unsigned char)(v >> a); else p[n+3] = 0xff;
     }
    }
 row += pitch;
 } while (--rows);
 }
  }
 }
 return true;
}



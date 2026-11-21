__declspec(noinline) unsigned __stdcall FUN_004193C0(unsigned kind, unsigned value) { switch (kind) { case 8: case 9: case 100: return value; case 1: return value * 4; case 2: return (value * 3 + 3) & 0xfffffffc; default: return 0; } }
unsigned __stdcall FUN_00419970(unsigned, unsigned, unsigned);
class GImageBase {
public:
 unsigned format, width, height, pitch;
 unsigned char* data;
 unsigned size, levels;
 void* GetMipLevelData(unsigned level, unsigned* pWidth, unsigned* pHeight, unsigned* pPitch);
};
// FUNCTION: 0x00419A00
void* GImageBase::GetMipLevelData(unsigned level, unsigned* pWidth, unsigned* pHeight, unsigned* pPitch)
{
 if (level > levels) return 0;
 if (!level) {
  if (pWidth) *pWidth = width;
  if (pHeight) *pHeight = height;
  if (pPitch) *pPitch = pitch;
  return data;
 }
 unsigned count = level;
 level = (unsigned)data;
 unsigned w = width, h = height;
 if (count > 0) {
  unsigned kind = format;
  for (unsigned i = 0; i < count; ++i) {
  level += FUN_00419970(kind, w, h);
  w >>= 1; if (w < 1) w = 1;
  h >>= 1; if (h < 1) h = 1;
  }
 }
 if (pWidth) *pWidth = w;
 if (pHeight) *pHeight = h;
 if (pPitch) *pPitch = FUN_004193C0(format, w);
 return level < (unsigned)(data + size) ? (void*)level : 0;
}




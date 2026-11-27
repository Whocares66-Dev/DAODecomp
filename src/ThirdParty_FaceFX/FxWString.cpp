#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxWString.h"
#include <string.h>
#include <wchar.h>

// FUNCTION: 0x0084C660
wchar_t *__cdecl OC3Ent::Face::FxWString::WidenChars(wchar_t *dst,
                                                     const char *src,
                                                     unsigned int n) {
  unsigned int i = 0;
  if (n <= 0u)
    goto done;
  do {
    dst[i] = (wchar_t)btowc((int)src[i]);
    ++i;
  } while (i < n);
done:
  return dst;
}

// FUNCTION: 0x0084C6A0
OC3Ent::Face::FxWString::FxWString(const char *ansi) {
  unsigned int n = strlen(ansi);
  unk4 = (n + 1) * 2;
  data = (wchar_t *)FxAlloc(unk4);
  WidenChars(data, ansi, n);
  data[n] = 0;
}

// FUNCTION: 0x0084C6F0
OC3Ent::Face::FxWString::~FxWString() {
  if (data) {
    OC3Ent::Face::FxFree(data, unk4);
    data = 0;
    unk4 = 0;
  }
}

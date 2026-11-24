#include <string.h>
#pragma intrinsic(memcmp)
#include "ECBase/ECString.h"

namespace ECFileAccess { class JPGFileAccess { public: bool ReadExifMakerNote(void*, unsigned int, unsigned int); void ParseScreenshotInfo(ECBase::ECString*); }; }
// FUNCTION: 0x004E34C0
bool ECFileAccess::JPGFileAccess::ReadExifMakerNote(void* p, unsigned int a, unsigned int b) {
 char* src = (char*)p + a;
 if (strcmp(src, "UNICODE") != 0) return false;
 unsigned int offset = a + b;
 unsigned short saved = *(unsigned short*)((char*)p + offset);
 *(unsigned short*)((char*)p + offset) = 0;
 ECBase::ECString s((wchar_t*)(src + 8));
 *(unsigned short*)((char*)p + offset) = saved;
 ParseScreenshotInfo(&s);
 return true;
}




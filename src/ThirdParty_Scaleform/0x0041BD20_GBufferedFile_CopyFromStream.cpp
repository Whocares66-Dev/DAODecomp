#include "GFile.h"  // verified class header (tools/adopt.py)
class GBufferedFile : public GFile {
public:
 virtual int CopyFromStream(GFile*, int);
};
// FUNCTION: 0x0041BD20
int GBufferedFile::CopyFromStream(GFile* stream, int count) {
 char buffer[0x4000];
 int total = 0;
 while (count) {
   int size = 1;
   if (count <= 0x4000) size = count;
   int read = (reinterpret_cast<int (__thiscall**)(GFile*, void*, int)>(*reinterpret_cast<void***>(stream))[10])(stream, buffer, size);
   int written = 0;
   if (read > 0) written = (reinterpret_cast<int (__thiscall**)(GFile*, const void*, int)>(*reinterpret_cast<void***>(this))[9])(this, buffer, read);
   total += written;
   count -= written;
   if (written < size) break;
 }
 return total;
}


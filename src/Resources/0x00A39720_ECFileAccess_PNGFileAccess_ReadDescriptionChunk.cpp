#include "ECFileAccess/FileAccess.h"
#include <string.h>
void* operator_new(unsigned int);
void operator_delete(void*);
extern unsigned char DAT_00af0460, DAT_00af0461;
extern unsigned char DAT_00b58ce4[];
namespace ECFileAccess {
class PNGFileAccess : public FileAccess {
public:
 unsigned int crcTable[256]; unsigned char descriptionWritten;
 void ReadDescriptionChunk();
};
}
// FUNCTION: 0x00A39720
void ECFileAccess::PNGFileAccess::ReadDescriptionChunk() {
 unsigned char buf[8];
 descriptionWritten = 0;
 if (handle == (void*)-1) return;
 unsigned int pos = Tell();
 Seek(DAT_00af0460,0,0);
 Read(buf,8,1);
 if (!memcmp(DAT_00b58ce4,buf,8)) {
  unsigned char* data = (unsigned char*)operator_new(46);
  unsigned int n = Read(buf,4,2);
  while (n > 0) {
   int len = (((buf[0]*256+buf[1])*256+buf[2])*256+buf[3])+4;
   if (len == 46 && !memcmp(buf+4,"bwDADescription",4)) {
    Read(data,46,1);
    if (!memcmp(data,"Description",46)) descriptionWritten = 1;
    break;
   }
   Seek(DAT_00af0461,len,0);
   n = Read(buf,4,2);
  }
  operator_delete(data);
 }
 Seek(DAT_00af0460,pos,0);
}


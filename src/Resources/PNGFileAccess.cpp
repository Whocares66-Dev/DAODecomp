#include "ECFileAccess/PNGFileAccess.h"
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#include "ECFileAccess/FileAccess.h"
#include <string.h>

extern unsigned char DAT_00AF0460;

extern unsigned char DAT_00AF0462;

extern unsigned char DAT_00B58CEC[];

extern unsigned char DAT_00af0460, DAT_00af0461;

extern unsigned char DAT_00b58ce4[];


// From src/Resources/0x00720750_ECFileAccess_PNGFileAccess_PNGFileAccess.cpp
// FUNCTION: 0x00720750
ECFileAccess::PNGFileAccess::~PNGFileAccess() {}

// From src/Resources/0x00A39560_ECFileAccess_PNGFileAccess_BuildCrcTable.cpp
// FUNCTION: 0x00A39560
void ECFileAccess::PNGFileAccess::BuildCrcTable() {
    unsigned int n = 0;
    do {
        unsigned int c = n >> 1;
        if (n & 1) {
            c ^= 0xedb88320;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        crcTable[n] = c;
        n = n + 1;
    } while ((int)n < 256);
}

// From src/Resources/0x00A39600_ECFileAccess_PNGFileAccess_ComputeCrc.cpp
// FUNCTION: 0x00A39600
unsigned int ECFileAccess::PNGFileAccess::ComputeCrc(unsigned char* data, unsigned int length) {
    unsigned int crc = 0xffffffff;
    unsigned int i = 0;
    if (length > 0) {
        do {
            crc = (crc >> 8) ^ crcTable[(data[i] ^ crc) & 0xff];
            i = i + 1;
        } while (i < length);
    }
    return ~crc;
}

// From src/Resources/0x00A39650_ECFileAccess_PNGFileAccess_WriteDescriptionAndEndChunks.cpp
// FUNCTION: 0x00A39650
void ECFileAccess::PNGFileAccess::WriteDescriptionAndEndChunks() {
    if (handle != (void*)-1 && descriptionWritten == 0) {
        unsigned char buf[12];
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        buf[3] = 0;
        buf[4] = 0x49;
        buf[5] = 0x45;
        buf[6] = 0x4e;
        buf[7] = 0x44;
        buf[8] = 0xae;
        buf[9] = 0x42;
        buf[10] = 0x60;
        buf[11] = 0x82;
        unsigned int distance = Tell();
        Seek(DAT_00AF0462, -12, -1);
        Write(DAT_00B58CEC, 0x36, 1);
        Write(buf, 0xc, 1);
        descriptionWritten = 1;
        Seek(DAT_00AF0460, (long)distance, 0);
    }
}

// From src/Resources/0x00A39720_ECFileAccess_PNGFileAccess_ReadDescriptionChunk.cpp
// FUNCTION: 0x00A39720
void ECFileAccess::PNGFileAccess::ReadDescriptionChunk() {
 unsigned char buf[8];
 descriptionWritten = 0;
 if (handle == (void*)-1) return;
 unsigned int pos = Tell();
 Seek(DAT_00af0460,0,0);
 Read(buf,8,1);
 if (!memcmp(DAT_00b58ce4,buf,8)) {
  unsigned char* data = (unsigned char*)::operator new(46);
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
  ::operator delete(data);
 }
 Seek(DAT_00af0460,pos,0);
}

// From src/Resources/0x00A39A00_ECFileAccess_PNGFileAccess_PNGFileAccess.cpp
// FUNCTION: 0x00A39A00
ECFileAccess::PNGFileAccess::PNGFileAccess(void* a1, void* a2, void* a3, void* a4)
    : FileAccess(a1, (unsigned int)a2, (unsigned int)a3, (int)a4) {
    BuildCrcTable();
    ReadDescriptionChunk();
}

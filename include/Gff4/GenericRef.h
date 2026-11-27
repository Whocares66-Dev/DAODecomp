#pragma once
// Drafted by tools/gen_headers.py for Gff4::GenericRef: verify and fix; every
// line is from what matched files prove. sizeof 0x10 (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
#include <string>
class Block;

namespace Gff4 {
class GenericRef {
public:
  float GetFloat();                                 // 0x00702840
  int GetInt32();                                   // 0x00702870
  unsigned int *GetStructReader(unsigned int *out); // 0x004D53E0
  void *GetWideString(void *outWString);            // 0x00702560
  void SetFloat(float value);                       // 0x00702800
  void SetInt32(int value);                         // 0x007027C0
  void SetUInt32(unsigned int value);               // 0x00702B80
  void SetWideString(std::wstring value);           // 0x00702AC0

  Block *block;           // +0x0
  unsigned int imageSize; // +0x4
  unsigned int a;         // +0x8
  unsigned int unkC;      // +0xC
};
} // namespace Gff4
typedef char Gff4__GenericRef_off_block[offsetof(Gff4::GenericRef, block) == 0x0
                                            ? 1
                                            : -1];
typedef char Gff4__GenericRef_off_imageSize
    [offsetof(Gff4::GenericRef, imageSize) == 0x4 ? 1 : -1];
typedef char
    Gff4__GenericRef_off_a[offsetof(Gff4::GenericRef, a) == 0x8 ? 1 : -1];
typedef char
    Gff4__GenericRef_off_unkC[offsetof(Gff4::GenericRef, unkC) == 0xC ? 1 : -1];
typedef char Gff4__GenericRef_size[sizeof(Gff4::GenericRef) == 0x10 ? 1 : -1];

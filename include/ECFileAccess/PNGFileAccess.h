#pragma once
#include <stddef.h>
#include "ECFileAccess/FileAccess.h"
#include "ECBase/ECString.h"

namespace ECFileAccess {
class PNGFileAccess : public FileAccess {
public:
  virtual ~PNGFileAccess(); // slot 0, 0x00720760 (scalar deleting)
  PNGFileAccess(void *a1, void *a2, void *a3, void *a4); // 0x00A39A00
  PNGFileAccess(const ECBase::ECString &path, unsigned int access,
                unsigned int disposition, int accessHint); // 0x00A39A00
  void BuildCrcTable();                                    // 0x00A39560
  unsigned int ComputeCrc(unsigned char *data,
                          unsigned int length); // 0x00A39600
  void ReadDescriptionChunk();                  // 0x00A39720
  bool FindTextChunk(const ECBase::ECString &keyword,
                     unsigned int *outOffset);              // 0x00A39A80
  bool ReadTextChunk(void *keyword, ECBase::ECString *out); // 0x00A39E20
  bool ReadTextChunk(const ECBase::ECString &keyword,
                     ECBase::ECString *out); // 0x00A39E20
  void WriteTextChunk(const ECBase::ECString &keyword,
                      const ECBase::ECString &text); // 0x00A39F80
  void WriteDescriptionAndEndChunks();               // 0x00A39650

  unsigned int crcTable[256];       // +0x48
  unsigned char descriptionWritten; // +0x448
};
} // namespace ECFileAccess
typedef char
    PNGFileAccess_size[sizeof(ECFileAccess::PNGFileAccess) == 0x44C ? 1 : -1];
typedef char PNGFileAccess_crc
    [offsetof(ECFileAccess::PNGFileAccess, crcTable) == 0x48 ? 1 : -1];
typedef char PNGFileAccess_desc[offsetof(ECFileAccess::PNGFileAccess,
                                         descriptionWritten) == 0x448
                                    ? 1
                                    : -1];

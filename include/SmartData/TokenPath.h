#pragma once
#include "ECBase/ECString.h"
namespace SmartData {
class TokenPath {
public:
  ECBase::ECString text;
  union {
    int unk1C[28];
    int segs[14][2];
    struct {
      int padding[27];
      unsigned count;
    };
  };
  void *operator=(const TokenPath &other);
  ECBase::ECString GetSegment(unsigned index);
  void SplitText(ECBase::ECString *source, unsigned short sep, void *pairs,
                 void *count);
  TokenPath(const ECBase::ECString &path, int separatorMode);
};
} // namespace SmartData

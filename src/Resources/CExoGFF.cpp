#include "ECBase/ECString.h"
#include "CResRef.h"
// Local declarations use the engine string family called by this translation
// unit.

#include "ECBase/ECString.h"

struct ResRefBuffer {
  char data[65];
};

class CResGFF {
public:
  virtual ~CResGFF();
  CResGFF(unsigned short, const ECBase::ECString &, void *);
  int pad[(0x5c - 4) / 4];
  int field5c;
  int pad60[2];
  int GetRootStruct(unsigned int *);
  CResRef resRef;
  char padA9[0xB];
  unsigned int GetStructType(unsigned int *structHandle);
  int GetList(void *outList, unsigned int *structHandle, char *label);
  unsigned int GetListCount(void *list);
  int GetListElement(unsigned int *outStruct, void *list, unsigned int index);
  int ReadFieldINT(unsigned int *structHandle, char *label, int *success,
                   int defaultValue);
  CResRef ReadFieldCResRef(void *structRef, char *label, int *success,
                           const CResRef &defaultValue);
};

class CExoGFF : public CResGFF {
public:
  virtual ~CExoGFF(); // slot 0, 0x00A388D0
  CExoGFF(void *, unsigned short);
  ECBase::ECString name; // +0xB4
  int unkD0;
  int unkD4; // allocation size 0xD8
};

namespace ECFileAccess {
namespace Aliases {
unsigned int Get();
}
} // namespace ECFileAccess

class ECResMan {
public:
  ECBase::ECString GetExtensionForType(const unsigned int &);
};

#include <stddef.h>
namespace {
typedef CExoGFF StdLayoutClass0;
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0xB4 ? 1 : -1];
typedef char
    StdOffset0_unkD0[offsetof(StdLayoutClass0, unkD0) == 0xD0 ? 1 : -1];
} // namespace

// From src/Resources/0x00A38860_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A38860
CExoGFF::~CExoGFF() {}

// From src/Resources/0x00A388F0_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A388F0
CExoGFF::CExoGFF(void *filename, unsigned short type)
    : CResGFF(type,
              ((ECResMan *)ECFileAccess::Aliases::Get())
                  ->GetExtensionForType((unsigned int)type)
                  .ToUpperAscii()
                  .c_str(),
              filename) {
  resRef.CopyLowered(*(const CResRef *)filename);
  unkD0 = 0;
}

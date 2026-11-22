#include <stdio.h>
#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
namespace NXU {
extern unsigned DAT_00b39a60;
static __forceinline unsigned find(const TiXmlString& s, char ch) {
 if (s.length() > 0) {
  const char* p = s.data();
  while (*p) { if (*p == ch) return p - s.data(); ++p; }
 }
 return DAT_00b39a60;
}
class TiXmlBase { public: static void PutString(const TiXmlString&, TiXmlString*); char pad[0x14]; };
void nxu_fprintf(FILE*, const char*, ...);
class TiXmlAttribute : public TiXmlBase { public: TiXmlString name, value; void Print(FILE*, int) const; };
}
// FUNCTION: 0x008D6B20
void NXU::TiXmlAttribute::Print(FILE* file, int depth) const {
 TiXmlString n, v;
 TiXmlBase::PutString(name, &n);
 TiXmlBase::PutString(value, &v);
 if (find(value, '"') == DAT_00b39a60)
  nxu_fprintf(file, "%s=\"%s\"", n.data(), v.data());
 else
  nxu_fprintf(file, "%s='%s'", n.data(), v.data());
}


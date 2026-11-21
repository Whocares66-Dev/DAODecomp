#include <stdio.h>
namespace NXU {
extern int DAT_00c3ec58;
extern unsigned DAT_00b39a60;
class TiXmlString {
public:
 struct Rep { unsigned size; unsigned capacity; char data[1]; };
 Rep* rep;
 TiXmlString() : rep((Rep*)&DAT_00c3ec58) {}
 ~TiXmlString() { if (rep != (Rep*)&DAT_00c3ec58) ::operator delete(rep); }
 const char* c_str() const { return rep->data; }
 unsigned find(char ch) const {
  if (rep->size > 0) {
   const char* p = rep->data;
   while (*p) { if (*p == ch) return p - rep->data; ++p; }
  }
  return DAT_00b39a60;
 }
};
class TiXmlBase { public: static void PutString(const TiXmlString&, TiXmlString*); char pad[0x14]; };
void nxu_fprintf(FILE*, const char*, ...);
class TiXmlAttribute : public TiXmlBase { public: TiXmlString name, value; void Print(FILE*, int) const; };
}
// FUNCTION: 0x008D6B20
void NXU::TiXmlAttribute::Print(FILE* file, int depth) const {
 TiXmlString n, v;
 TiXmlBase::PutString(name, &n);
 TiXmlBase::PutString(value, &v);
 if (value.find('"') == DAT_00b39a60)
  nxu_fprintf(file, "%s=\"%s\"", n.c_str(), v.c_str());
 else
  nxu_fprintf(file, "%s='%s'", n.c_str(), v.c_str());
}

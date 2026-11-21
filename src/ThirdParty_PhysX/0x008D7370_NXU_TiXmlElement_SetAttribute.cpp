#include <string.h>
#pragma intrinsic(strlen)
extern int DAT_00c3ec58;
class TiXmlAttribute;
class TiXmlAttributeSet { public: void Add(TiXmlAttribute*); };
class TiXmlDocument;
class TiXmlNode { public: TiXmlDocument* GetDocument(); };
namespace NXU {
class TiXmlParsingData;
class TiXmlDocument { public: void SetError(int,const char*,TiXmlParsingData*,int); };
class TiXmlString { public: char* rep; TiXmlString(const char*); ~TiXmlString() { if (rep != (char*)&DAT_00c3ec58) delete[] rep; } TiXmlString& assign(const char*,unsigned); };
class TiXmlAttribute { public: TiXmlAttribute(const char*,const char*); char pad[0x18]; TiXmlString value; char pad1[8]; };
class TiXmlAttributeSet { public: TiXmlAttribute* Find(const TiXmlString&) const; void Add(TiXmlAttribute* p) { ((::TiXmlAttributeSet*)this)->Add((::TiXmlAttribute*)p); } };
class TiXmlElement { public: char pad[0x2c]; TiXmlAttributeSet attributeSet; void SetAttribute(const char*,const char*); };
}
NXU::TiXmlString::TiXmlString(const char* str) {
 unsigned len = strlen(str);
 if (len) {
  rep = (char*)new unsigned[(len + 15) / 4];
  *(unsigned*)rep = len;
  rep[len + 8] = 0;
  *((unsigned*)rep + 1) = len;
 } else { rep = (char*)&DAT_00c3ec58; }
 memcpy(rep + 8, str, *(unsigned*)rep);
}
// FUNCTION: 0x008D7370
void NXU::TiXmlElement::SetAttribute(const char* name, const char* value) {
 TiXmlString n(name); TiXmlString v(value);
 TiXmlAttribute* a = attributeSet.Find(n);
 if (a) a->value.assign(value, strlen(value));
 else {
  a = new TiXmlAttribute(name, value);
  if (a) attributeSet.Add(a);
  else { TiXmlDocument* doc = (TiXmlDocument*)((::TiXmlNode*)this)->GetDocument(); if (doc) doc->SetError(3,0,0,0); }
 }
}

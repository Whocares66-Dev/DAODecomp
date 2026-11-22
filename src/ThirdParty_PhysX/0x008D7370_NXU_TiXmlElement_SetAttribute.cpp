#include <string.h>
#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
namespace NXU { class TiXmlAttribute; }
// This header embeds a trivial string layout for its sentinel union.
// Keep that layout on the attribute and use the full string type for Find.
#pragma push_macro("TiXmlString")
#define TiXmlString TiXmlAttributeNameLayout
// The sentinel needs a trivial storage type. Keep the public methods
// declared with the constructed attribute type used by their callers.
#define TiXmlAttribute TiXmlAttributeLayout
#pragma push_macro("TiXmlAttribute")
#undef TiXmlAttribute
#pragma push_macro("TiXmlAttribute")
#define TiXmlAttribute TiXmlAttributeLayout
#define Remove __pragma(pop_macro("TiXmlString")) __pragma(pop_macro("TiXmlAttribute")) Remove
#define union __pragma(pop_macro("TiXmlAttribute")) union
#include "NXU/TiXmlAttributeSet.h"
#undef union
#undef TiXmlAttribute
#undef Remove
#pragma intrinsic(strlen)
class TiXmlAttribute;
class TiXmlAttributeSet { public: void Add(TiXmlAttribute*); };
class TiXmlDocument;
class TiXmlNode { public: TiXmlDocument* GetDocument(); };
namespace NXU {
// The set header describes the attribute storage but omits its constructor.
class TiXmlAttribute : public TiXmlAttributeLayout {
public:
    TiXmlAttribute(const char* name, const char* value);
};
class TiXmlParsingData;
class TiXmlDocument { public: void SetError(int,const char*,TiXmlParsingData*,int); };
class TiXmlElement { public: char pad[0x2c]; TiXmlAttributeSet attributeSet; void SetAttribute(const char*,const char*); };
}
NXU::TiXmlString::TiXmlString(const char* str) {
 unsigned len = strlen(str);
 if (len) {
  rep = (char*)new unsigned[(len + 15) / 4];
  *(unsigned*)rep = len;
  rep[len + 8] = 0;
  *((unsigned*)rep + 1) = len;
 } else { rep = (char*)DAT_00c3ec58; }
 memcpy(rep + 8, str, *(unsigned*)rep);
}
// FUNCTION: 0x008D7370
void NXU::TiXmlElement::SetAttribute(const char* name, const char* value) {
 TiXmlString n(name); TiXmlString v(value);
 TiXmlAttribute* a = attributeSet.Find(n);
 if (a) reinterpret_cast<TiXmlString*>(a->pad1)->assign(value, strlen(value));
 else {
  a = new TiXmlAttribute(name, value);
  if (a) reinterpret_cast<::TiXmlAttributeSet*>(&attributeSet)->Add(reinterpret_cast<::TiXmlAttribute*>(a));
  else { TiXmlDocument* doc = (TiXmlDocument*)((::TiXmlNode*)this)->GetDocument(); if (doc) doc->SetError(3,0,0,0); }
 }
}

#include "NXU/TiXmlString.h"
// The attribute-set header carries its own string layout and omits Next.
#define TiXmlString TiXmlAttributeString
#define next next; TiXmlAttribute* Next()
#include "NXU/TiXmlAttributeSet.h"
#undef next
#undef TiXmlString
namespace NXU {
class TiXmlNode {
public:
 virtual ~TiXmlNode(); virtual void Print(); virtual void Parse(); virtual void StreamOut(TiXmlString*);
 char pad04[0x14]; TiXmlNode* firstChild; char pad1c[4]; TiXmlString value; char pad24[4]; TiXmlNode* nextSibling;
};
__forceinline TiXmlAttribute* First(TiXmlAttributeSet& s) { return s.sentinel.next == &s.sentinel ? 0 : s.sentinel.next; }
class TiXmlElement : public TiXmlNode {
public:
 void StreamOut(TiXmlString*);
 TiXmlAttributeSet attributeSet;
};
}
// FUNCTION: 0x008D6760
void NXU::TiXmlElement::StreamOut(TiXmlString* out) {
 out->append("<", 1);
 out->append(value.rep + 8, *(unsigned*)value.rep);
 for (TiXmlAttribute* attr = First(attributeSet); attr; attr = attr->Next()) { out->append(" ",1); reinterpret_cast<TiXmlNode*>(attr)->StreamOut(out); }
 if (firstChild) {
  out->append(">", 1);
  for (TiXmlNode* node = firstChild; node; node = node->nextSibling) node->StreamOut(out);
  out->append("</", 2);
  out->append(value.rep + 8, *(unsigned*)value.rep);
  out->append(">", 1);
 } else out->append(" />", 3);
}


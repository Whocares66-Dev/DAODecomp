namespace NXU {
class TiXmlString { public: char* rep_; TiXmlString& append(const char*, unsigned); };
class TiXmlNode {
public:
 virtual ~TiXmlNode(); virtual void Print(); virtual void Parse(); virtual void StreamOut(TiXmlString*);
 char pad04[0x14]; TiXmlNode* firstChild; char pad1c[4]; TiXmlString value; char pad24[4]; TiXmlNode* nextSibling;
};
class TiXmlAttribute {
public:
 virtual ~TiXmlAttribute(); virtual void Print(); virtual void Parse(); virtual void StreamOut(TiXmlString*);
 TiXmlAttribute* Next(); int unk04[6]; TiXmlAttribute* prev; TiXmlAttribute* next;
};
class TiXmlAttributeSet { public: TiXmlAttribute sentinel; __forceinline TiXmlAttribute* First() { return sentinel.next == &sentinel ? 0 : sentinel.next; } };
class TiXmlElement : public TiXmlNode {
public:
 void StreamOut(TiXmlString*);
 TiXmlAttributeSet attributeSet;
};
}
// FUNCTION: 0x008D6760
void NXU::TiXmlElement::StreamOut(TiXmlString* out) {
 out->append("<", 1);
 out->append(value.rep_ + 8, *(unsigned*)value.rep_);
 for (TiXmlAttribute* attr = attributeSet.First(); attr; attr = attr->Next()) { out->append(" ",1); attr->StreamOut(out); }
 if (firstChild) {
  out->append(">", 1);
  for (TiXmlNode* node = firstChild; node; node = node->nextSibling) node->StreamOut(out);
  out->append("</", 2);
  out->append(value.rep_ + 8, *(unsigned*)value.rep_);
  out->append(">", 1);
 } else out->append(" />", 3);
}

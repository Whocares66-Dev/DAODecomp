#include <stddef.h>
class TiXmlParsingData;
class TiXmlDocument;
class TiXmlBase {
public:
 virtual ~TiXmlBase();
 virtual void Print(void*, int) const;
 virtual const char* Parse(const char*, TiXmlParsingData*, int);
 static const char* SkipWhiteSpace(const char*, int);
 static bool StringEqual(const char*, const char*, bool, int);
 static bool condenseWhiteSpace;
};
class TiXmlNode : public TiXmlBase {
public:
 TiXmlDocument* GetDocument();
 void LinkEndChild(TiXmlNode*);
 TiXmlNode* FUN_008DEA50(const char*, int);
 char pad[44];
};
class TiXmlDocument : public TiXmlNode {
public:
 void SetError(int, const char*, TiXmlParsingData*, int);
};
class TiXmlText : public TiXmlNode {
public:
 TiXmlText(const char*);
 bool Blank() const;
};
class TiXmlElement : public TiXmlNode {
public:
 const char* FUN_008DEC80(const char*, TiXmlParsingData*, int);
};
// Reads the element's text and child nodes until its closing tag.
// FUNCTION: 0x008DEC80
const char* TiXmlElement::FUN_008DEC80(const char* p, TiXmlParsingData* data, int encoding) {
 TiXmlDocument* document = GetDocument();
 const char* pWithWhiteSpace = p;
 p = SkipWhiteSpace(p, encoding);
 while (p && *p) {
  if (*p != '<') {
   TiXmlText* textNode = new TiXmlText("");
   if (!textNode) {
    if (document) document->SetError(3, 0, 0, encoding);
    return 0;
   }
   if (TiXmlBase::condenseWhiteSpace) p = textNode->Parse(p, data, encoding);
   else p = textNode->Parse(pWithWhiteSpace, data, encoding);
   if (!textNode->Blank()) LinkEndChild(textNode);
   else delete textNode;
  } else {
   if (StringEqual(p, "</", false, encoding)) return p;
   TiXmlNode* node = FUN_008DEA50(p, encoding);
   if (node) {
    p = node->Parse(p, data, encoding);
    LinkEndChild(node);
   } else return 0;
  }
  pWithWhiteSpace = p;
  p = SkipWhiteSpace(p, encoding);
 }
 if (!p) { if (document) document->SetError(6, 0, 0, encoding); }
 return p;
}

#include <stdlib.h>
#include <string.h>
namespace std { class wstring { char pad[28]; public: __declspec(noalias) wstring(); __declspec(noalias) wstring(const char*); __declspec(noalias) ~wstring(); __declspec(noalias) wstring& operator=(const wstring&); }; }
namespace NXU { class TiXmlAttribute { public: int pad0[8]; TiXmlAttribute* next; }; }
class TiXmlAttributeSet { public: NXU::TiXmlAttribute sentinel; __forceinline NXU::TiXmlAttribute* First() const { return sentinel.next == &sentinel ? 0 : sentinel.next; } };
class TiXmlElement;
class TiXmlNode { public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual TiXmlElement* ToElement();
 char pad4[0x1c]; char* valueRep; char pad24[8];
 TiXmlNode* FirstChild(const char*); TiXmlElement* FirstChildElement(const char*); void* NextSiblingElement(const char*);
};
class TiXmlElement : public TiXmlNode { public: TiXmlAttributeSet attributeSet; __forceinline NXU::TiXmlAttribute* FirstAttribute() { return attributeSet.First(); } const char* Attribute(const char*); const char* GetText(); };
class AddInsManager { public:
 char pad0[0x68]; std::wstring w68,w84,wA0,wBC,wD8,wF4,w110,w12C,w148,w164,w180;
 char pad19c[0x140]; int unk2DC,unk2E0,unk2E4,unk2E8,unk2EC,unk2F0;
 void ParsePrereqItemWithStrref(NXU::TiXmlAttribute*);
 bool ParseAddInItemWithStrref(TiXmlNode*);
};
#define REF(name,field) e = node->FirstChildElement(name); if (e && e->Attribute("strref")) field = atol(e->Attribute("strref"));
#define TEXT(name,field) n = node->FirstChild(name); if (n && n->ToElement()) { std::wstring temp(n->ToElement()->GetText()); field = temp; }
// FUNCTION: 0x005F6C30
bool AddInsManager::ParseAddInItemWithStrref(TiXmlNode* node) {
 bool result = false;
 if (node) {
 std::wstring unused;
 TiXmlElement* e; TiXmlNode* n;
 REF("Title",unk2DC) TEXT("Title",w68)
 REF("Description",unk2E0) TEXT("Description",w84)
 TEXT("Image",wA0)
 REF("Rating",unk2E4) TEXT("Rating",wBC)
 REF("RatingDescription",unk2E8) TEXT("RatingDescription",wD8)
 REF("URL",unk2EC) TEXT("URL",wF4)
 TEXT("ReleaseDate",w110)
 TEXT("Version",w12C)
 TEXT("GameVersion",w148)
 REF("Publisher",unk2F0) TEXT("Publisher",w164)
 TEXT("Type",w180)
 e = node->FirstChildElement("PrereqList");
 if (e) for (e = e->FirstChildElement("PrereqItem"); e; e = (TiXmlElement*)e->NextSiblingElement("PrereqItem")) {
  NXU::TiXmlAttribute* attr = e->FirstAttribute();
  const char* name = e->valueRep + 8;
  if (name && strcmp(name,"PrereqItem") == 0) ParsePrereqItemWithStrref(attr);
 }
 result = true;
 }
 return result;
}


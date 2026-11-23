#include <string.h>
#include <windows.h>
#include "ECBase/ECString.h"
// Preserve the explicit out-of-line constructor call and temporary lifetime.
class Utf8Temporary {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline Utf8Temporary(const char* text) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~Utf8Temporary() { ((ECBase::ECString*)storage)->~ECString(); }
    __forceinline operator const ECBase::ECString&() const {
        return *(const ECBase::ECString*)storage;
    }
};
namespace NXU { class TiXmlAttribute { public: int pad0[8]; TiXmlAttribute* next; }; }
class TiXmlAttributeSet { public: NXU::TiXmlAttribute sentinel; __forceinline NXU::TiXmlAttribute* First() const { return sentinel.next == &sentinel ? 0 : sentinel.next; } };
class TiXmlElement;
class TiXmlNode { public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual TiXmlElement* ToElement();
 char pad4[0x1c]; char* valueRep; char pad24[8];
 TiXmlNode* FirstChild(const char*); TiXmlElement* FirstChildElement(const char*); TiXmlElement* NextSiblingElement(const char*);
};
class TiXmlElement : public TiXmlNode { public: TiXmlAttributeSet attributeSet; const char* GetText(); __forceinline NXU::TiXmlAttribute* FirstAttribute() { return attributeSet.First(); } };
namespace Online { void __cdecl ParseReleaseDate(ECBase::ECString&); }
class AddInsManager { public:
 char pad0[0x30]; ECBase::ECString w30,w4c,w68,w84,wA0,wBC,wD8,wF4,w110,w12C,w148,w164,w180; char pad19c[0x18]; ECBase::ECString langs[10];
 ECBase::ECString ReadLocalizedText(TiXmlElement*); void ParsePrereqItem(NXU::TiXmlAttribute*, void*); bool ParseAddInItem(TiXmlNode*);
};
// FUNCTION: 0x005F65C0
bool AddInsManager::ParseAddInItem(TiXmlNode* node) {
 bool result = false;
 if (node) {
 w68 = ReadLocalizedText(node->FirstChildElement("Title"));
 w84 = ReadLocalizedText(node->FirstChildElement("Description"));
 wBC = ReadLocalizedText(node->FirstChildElement("Rating"));
 wD8 = ReadLocalizedText(node->FirstChildElement("RatingDescription"));
 wF4 = ReadLocalizedText(node->FirstChildElement("URL"));
 w164 = ReadLocalizedText(node->FirstChildElement("Publisher"));
 TiXmlElement* title = node->FirstChildElement("Title");
 if (title) {
 TiXmlElement* child;
 child = title->FirstChildElement("en-us");
 if (child && child->ToElement()) langs[0].AssignUtf8(child->ToElement()->GetText());
 child = title->FirstChildElement("fr-fr");
 if (child && child->ToElement()) langs[1].AssignUtf8(child->ToElement()->GetText());
 child = title->FirstChildElement("it-it");
 if (child && child->ToElement()) langs[2].AssignUtf8(child->ToElement()->GetText());
 child = title->FirstChildElement("de-de");
 if (child && child->ToElement()) langs[3].AssignUtf8(child->ToElement()->GetText());
 child = title->FirstChildElement("es-es");
 if (child && child->ToElement()) langs[4].AssignUtf8(child->ToElement()->GetText());
 child = title->FirstChildElement("pl-pl");
 if (child && child->ToElement()) langs[5].AssignUtf8(child->ToElement()->GetText());
 child = title->FirstChildElement("ru-ru");
 if (child && child->ToElement()) langs[6].AssignUtf8(child->ToElement()->GetText());
 child = title->FirstChildElement("pseudo");
 if (child && child->ToElement()) langs[7].AssignUtf8(child->ToElement()->GetText());
 child = title->FirstChildElement("cs-cz");
 if (child && child->ToElement()) langs[8].AssignUtf8(child->ToElement()->GetText());
 child = title->FirstChildElement("hu-hu");
 if (child && child->ToElement()) langs[9].AssignUtf8(child->ToElement()->GetText());
 }
 TiXmlNode* child;
 child = node->FirstChild("Image");
 if (child && child->ToElement()) { wA0 = Utf8Temporary(child->ToElement()->GetText()); }
 child = node->FirstChild("ReleaseDate");
 if (child && child->ToElement()) { w110 = Utf8Temporary(child->ToElement()->GetText()); Online::ParseReleaseDate(w110); }
 child = node->FirstChild("Version");
 if (child && child->ToElement()) { w12C = Utf8Temporary(child->ToElement()->GetText()); }
 child = node->FirstChild("GameVersion");
 if (child && child->ToElement()) { w148 = Utf8Temporary(child->ToElement()->GetText()); }
 child = node->FirstChild("Type");
 if (child && child->ToElement()) { w180 = Utf8Temporary(child->ToElement()->GetText()); }
 TiXmlElement* list = node->FirstChildElement("PrereqList");
 if (list) {
  for (TiXmlElement* item = list->FirstChildElement("PrereqItem"); item; item = item->NextSiblingElement("PrereqItem")) {
   const char* value = item->valueRep;
   NXU::TiXmlAttribute* attr = item->FirstAttribute();
   value += 8;
   if (value && strcmp(value, "PrereqItem") == 0) ParsePrereqItem(attr, item);
  }
 }
 result = true;
 }
 return result;
}


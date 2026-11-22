#include <string.h>
namespace std { struct wstring { int pad; wchar_t buf[8]; unsigned size, cap; wstring(const char*); ~wstring(); wstring& operator=(const wstring&); }; }
namespace ECBase { struct ECString : std::wstring { ECString(const char* s):std::wstring(s) {} std::wstring Trim(const wchar_t*); ECString* Assign(const wchar_t*); }; }
class String { public: long WideToLongSigned(); };
namespace NXU { class TiXmlAttribute; }
class TiXmlElement;
class TiXmlNode { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual TiXmlElement* ToElement(); TiXmlNode* FirstChild(const char*); TiXmlElement* FirstChildElement(const char*); void* NextSiblingElement(const char*); };
namespace NXU { class TiXmlAttributeSet { public: int sentinel[8]; TiXmlAttribute* first; __forceinline TiXmlAttribute* First() { return first == (TiXmlAttribute*)sentinel ? 0 : first; } }; }
class TiXmlElement : public TiXmlNode { public: int pad[10]; NXU::TiXmlAttributeSet attributeSet; const char* GetText(); __forceinline NXU::TiXmlAttribute* FirstAttribute() { return attributeSet.First(); } };
class OfferManager { public: static ECBase::ECString GetOfferXmlText(TiXmlElement*); };
namespace Online { void __cdecl ParseReleaseDate(std::wstring&); }
namespace DateTimeLocalization { bool __cdecl FormatNumber(std::wstring*,ECBase::ECString*,int); }
class AddInItem { public: std::wstring w00,w1c,w38,w54,w70,w8c,wa8,wc4,we0,wfc; ECBase::ECString w118; int unk134,unk138,unk13c,unk140,unk144,unk148; std::wstring w14c,w168,w184; static wchar_t* s_trimChars; bool ParseOfferFields(void*); void ParsePRCItem(NXU::TiXmlAttribute*); void ParsePrereqItem(NXU::TiXmlAttribute*,TiXmlElement*); };
// FUNCTION: 0x004A0010
bool AddInItem::ParseOfferFields(void* element) {
 bool result=false;
 if (element) {
 TiXmlElement* root=(TiXmlElement*)element;
 w00=OfferManager::GetOfferXmlText(root->FirstChildElement("Title")).Trim(s_trimChars);
 w1c=OfferManager::GetOfferXmlText(root->FirstChildElement("Description")).Trim(s_trimChars);
 wc4=OfferManager::GetOfferXmlText(root->FirstChildElement("Rating")).Trim(s_trimChars);
 we0=OfferManager::GetOfferXmlText(root->FirstChildElement("RatingDescription")).Trim(s_trimChars);
 wfc=OfferManager::GetOfferXmlText(root->FirstChildElement("URL")).Trim(s_trimChars);
 w168=OfferManager::GetOfferXmlText(root->FirstChildElement("Publisher")).Trim(s_trimChars);
 w184=OfferManager::GetOfferXmlText(root->FirstChildElement("Size")).Trim(s_trimChars);
 DateTimeLocalization::FormatNumber(&w184,(ECBase::ECString*)&w184,2);
 TiXmlNode* node=root->FirstChild("Image");
 if(node && node->ToElement()) (std::wstring&)w118=((ECBase::ECString*)&std::wstring(node->ToElement()->GetText()))->Trim(s_trimChars);
 if(!w118.size) w118.Assign(L"DefaultAddIn");
 node=root->FirstChild("ReleaseDate");
 if(node && node->ToElement()) { wa8=((ECBase::ECString*)&std::wstring(node->ToElement()->GetText()))->Trim(s_trimChars); Online::ParseReleaseDate(wa8); }
 node=root->FirstChild("Version");
 if(node && node->ToElement()) w70=((ECBase::ECString*)&std::wstring(node->ToElement()->GetText()))->Trim(s_trimChars);
 node=root->FirstChild("GameVersion");
 if(node && node->ToElement()) w8c=((ECBase::ECString*)&std::wstring(node->ToElement()->GetText()))->Trim(s_trimChars);
 node=root->FirstChild("Price");
 if(node && node->ToElement()) unk144=((String*)&std::wstring(node->ToElement()->GetText()))->WideToLongSigned();
 node=root->FirstChild("Type");
 if(node && node->ToElement()) unk138=((String*)&std::wstring(node->ToElement()->GetText()))->WideToLongSigned();
 TiXmlElement* list=root->FirstChildElement("PRCList");
 if(list) for(TiXmlElement* item=list->FirstChildElement("PRCItem");item;item=(TiXmlElement*)item->NextSiblingElement("PRCItem")) { NXU::TiXmlAttribute* attr = item->FirstAttribute(); const char* value = *(char**)((char*)item+0x20)+8; if(value && !strcmp(value,"PRCItem")) ParsePRCItem(attr); }
 list=root->FirstChildElement("PrereqList");
 if(list) for(TiXmlElement* item=list->FirstChildElement("PrereqItem");item;item=(TiXmlElement*)item->NextSiblingElement("PrereqItem")) { NXU::TiXmlAttribute* attr = item->FirstAttribute(); const char* value = *(char**)((char*)item+0x20)+8; if(value && !strcmp(value,"PrereqItem")) ParsePrereqItem(attr,item); }
 result=true;
 }
 return result;
}





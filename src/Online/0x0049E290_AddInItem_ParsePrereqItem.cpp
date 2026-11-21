#include <string.h>
#include <stdlib.h>
namespace std {
struct wstring { wchar_t buf[8]; int reserved; unsigned size; unsigned capacity; wstring(); wstring(const char*); ~wstring(); wstring& operator=(const wstring&); };
template<class T> struct vector { int pad[3]; void push_back(const T&); };
}
namespace ECBase { class ECString : public std::wstring { public: static void __cdecl Format(void*, unsigned short*, ...); }; }
namespace Online { class EntitlementInfo { public: std::wstring w00; int unk1c,unk20; std::wstring w24; EntitlementInfo(); ~EntitlementInfo(); }; }
struct PrereqItem : Online::EntitlementInfo {};
namespace NXU { class TiXmlAttribute { public: int pad0[5]; char* nameStr; char* valueStr; TiXmlAttribute* Next(); }; }
class TiXmlElement;
class OfferManager { public: static std::wstring GetOfferXmlText(TiXmlElement*); };
class AddInItem { public: int pad0[0x1b0/4]; std::vector<PrereqItem> v1b0; void ParsePrereqItem(NXU::TiXmlAttribute*,TiXmlElement*); };
// FUNCTION: 0x0049E290
void AddInItem::ParsePrereqItem(NXU::TiXmlAttribute* element,TiXmlElement* context) {
 PrereqItem info; int state=0;
 if(element) {
  do {
   const char* name=element->nameStr+8; const char* text=element->valueStr+8;
   if(!strcmp(name,"ProductID")) { info.unk1c=atol(text); state|=1; }
   else if(!strcmp(name,"microContentID")) { info.w00=text; state|=2; }
   else if(!strcmp(name,"Title")) {
    { std::wstring title(text); info.w24=title; }
    std::wstring b=OfferManager::GetOfferXmlText(context);
    if(b.size) info.w24=b;
    state|=4;
   } else state|=0x10;
   element=element->Next();
  } while(element);
  if(state==7) { v1b0.push_back(info); return; }
 }
 ECBase::ECString::Format(&ECBase::ECString(),(unsigned short*)L"Offers.xml : Invalid attribute data found in PrereqItem");
}


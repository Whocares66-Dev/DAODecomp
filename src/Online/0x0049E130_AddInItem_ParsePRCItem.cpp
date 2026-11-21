#include <string.h>
#include <stdlib.h>
namespace std { struct wstring; }

namespace NXU { class TiXmlAttribute { public: int pad0[5]; char* nameStr; char* valueStr; TiXmlAttribute* Next(); }; }
namespace std {
struct wstring { wchar_t buf[8]; int pad[3]; wstring(); wstring(const char*); ~wstring(); wstring& operator=(const wstring&); };
template<class T> struct vector { int pad[3]; void push_back(const T&); };
}
namespace ECBase { class ECString : public std::wstring { public: static void __cdecl Format(void*, unsigned short*, ...); }; }
struct PRCItem { std::wstring name; int id; };
class AddInItem { public: int pad0[0x1c0/4]; std::vector<PRCItem> prcItems; void ParsePRCItem(NXU::TiXmlAttribute*); };
// FUNCTION: 0x0049E130
void AddInItem::ParsePRCItem(NXU::TiXmlAttribute* element) {
 PRCItem item; int flags = 0;
 if (element) {
  do {
   const char* name = element->nameStr + 8; const char* text = element->valueStr + 8;
   if (!strcmp(name, "ProductID")) { item.id = atol(text); flags |= 1; }
   else if (!strcmp(name, "microContentID")) { item.name = text; flags |= 2; }
   element = element->Next();
  } while (element);
  if (flags == 3) { prcItems.push_back(item); return; }
 }
 ECBase::ECString::Format(&ECBase::ECString(), (unsigned short*)L"Offers.xml : Invalid attribute data found in PRCItem");
}





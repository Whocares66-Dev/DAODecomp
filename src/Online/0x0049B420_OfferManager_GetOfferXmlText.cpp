#include <stddef.h>
#include "ECBase/ECString.h"
class String : public ECBase::ECString { public: using ECBase::ECString::operator=; ECBase::ECString ToLowerAscii(); };
class Stub { public: ECBase::ECString* GetAddress_0xC(); };
class CClientOptions { public: char pad0[0x118]; Stub stub; };
extern CClientOptions* g_ClientOptions;
class TiXmlElement;
class TiXmlNode { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual TiXmlElement* ToElement(); TiXmlElement* FirstChildElement(const char*); };
class TiXmlElement : public TiXmlNode { public: const char* Attribute(const char*); const char* GetText(); };
class OfferManager { public: static ECBase::ECString GetOfferXmlText(TiXmlElement*); };
// FUNCTION: 0x0049B420
ECBase::ECString OfferManager::GetOfferXmlText(TiXmlElement* xmlElement) {
 ECBase::ECString result(L"");
 String text;
 if (g_ClientOptions) {
  text = *g_ClientOptions->stub.GetAddress_0xC();
  text = text.ToLowerAscii();
  if (xmlElement) {
   TiXmlElement* child = xmlElement->FirstChildElement(text.ToNarrow().c_str());
   const char* s = xmlElement->Attribute("DefaultText");
   if (child && child->ToElement()) s = child->ToElement()->GetText();
   else if (!s) s = xmlElement->GetText();
   if (s) result.AssignUtf8(s);
  }
 }
 return result;
}

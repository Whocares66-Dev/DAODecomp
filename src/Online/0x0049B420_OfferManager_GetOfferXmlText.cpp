#include <stddef.h>
namespace std {
class string {
public:
 int pad; union { char buf[16]; char* ptr; } data; unsigned size_, cap_;
 ~string() { if (cap_ >= 16) operator delete(data.ptr); cap_ = 15; size_ = 0; data.buf[0] = 0; }
 const char* c_str() const { return cap_ >= 16 ? data.ptr : data.buf; }
};
class wstring {
public:
 int pad; union { wchar_t buf[8]; wchar_t* ptr; } data; unsigned size_, cap_;
 wstring(); wstring(const wchar_t*); ~wstring();
 wstring& operator=(const wstring&);
 string FUN_004C3AE0();
};
}
namespace ECBase { class ECString : public std::wstring { public: ECString(const wchar_t* s) : std::wstring(s) {} void AssignUtf8(const char*); }; }
class String : public std::wstring { public: using std::wstring::operator=; std::wstring ToLowerAscii(); };
class Stub { public: std::wstring* GetAddress_0xC(); };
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
   TiXmlElement* child = xmlElement->FirstChildElement(text.FUN_004C3AE0().c_str());
   const char* s = xmlElement->Attribute("DefaultText");
   if (child && child->ToElement()) s = child->ToElement()->GetText();
   else if (!s) s = xmlElement->GetText();
   if (s) result.AssignUtf8(s);
  }
 }
 return result;
}

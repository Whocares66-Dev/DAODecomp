#include <stddef.h>
namespace ECMemory { void __cdecl Free(void*); }
namespace std {
class string {
public:
    int alloc; char buf[16]; unsigned len, cap;
    ~string() { if (cap >= 16) ECMemory::Free(*(void**)buf); cap=15; len=0; buf[0]=0; }
    const char* c_str() const { return cap >= 16 ? *(const char**)buf : buf; }
};
class wstring {
    int a; wchar_t buf[8]; int b, c;
public:
    wstring(); wstring(const wchar_t*); ~wstring();
    wstring& operator=(const wstring&);
    wstring ToLowerAscii();
    string FUN_004C3AE0();
};
}
namespace ECBase { class ECString : public std::wstring { public: __forceinline ECString(const wchar_t* s) : std::wstring(s) {} void AssignUtf8(const char*); }; }
class Stub { public: std::wstring* GetAddress_0xC(); };
class CClientOptions { public: char pad[0x118]; Stub unk118; };
extern CClientOptions* g_ClientOptions;
class TiXmlElement;
class TiXmlNode { public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual TiXmlElement* ToElement();
 TiXmlElement* FirstChildElement(const char*);
};
class TiXmlElement : public TiXmlNode { public: const char* Attribute(const char*); const char* GetText(); };
class AddInsManager { public: static ECBase::ECString __stdcall ReadLocalizedText(TiXmlElement* node); };
// FUNCTION: 0x005F1530
ECBase::ECString __stdcall AddInsManager::ReadLocalizedText(TiXmlElement* node)
{
 ECBase::ECString result(L"");
 std::wstring lang;
 if (g_ClientOptions) {
  lang = *g_ClientOptions->unk118.GetAddress_0xC();
  lang = lang.ToLowerAscii();
  if (node) {
   TiXmlElement* child = node->FirstChildElement(lang.FUN_004C3AE0().c_str());
   const char* text = node->Attribute("DefaultText");
   if (child && child->ToElement()) text = child->ToElement()->GetText();
   else if (!text) text = node->GetText();
   if (text) result.AssignUtf8(text);
  }
 }
 return result;
}






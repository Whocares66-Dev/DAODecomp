namespace std {
struct wstring {
 int unk0; int u[4]; int size14; unsigned int capacity;
 wstring(); wstring(const wchar_t*); ~wstring();
 const wchar_t* c_str() const { return capacity >= 8 ? (const wchar_t*)u[0] : (const wchar_t*)u; }
};
}
namespace ECFileAccess { struct Aliases { static unsigned int Get(); }; }
class String : public std::wstring { public: std::wstring ToUpperAscii(); };
class ECResMan { public: String GetExtensionForType(const unsigned int&); };
struct ResRefBuffer { char data[65]; };
class CResRef { public: int pad[0x4c/4]; ResRefBuffer CopyLowered(void*); };
class CResGFF { public: virtual ~CResGFF(); CResGFF(unsigned short, const std::wstring&, void*); int pad[(0x68-4)/4]; CResRef resRef; };
class CExoGFF : public CResGFF { public: std::wstring name; int unkD0; CExoGFF(void*, unsigned short); virtual ~CExoGFF(); };
// FUNCTION: 0x00A388F0
CExoGFF::CExoGFF(void* filename, unsigned short type)
 : CResGFF(type, ((ECResMan*)ECFileAccess::Aliases::Get())->GetExtensionForType((unsigned int)type).ToUpperAscii().c_str(), filename)
{
 resRef.CopyLowered(filename);
 unkD0 = 0;
}



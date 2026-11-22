// CTlkTable uses the shared ABI layout, while ECString specializes the VC string.
#define ECString TlkECString
#include "CTlkTable.h"
#undef ECString
#define vector VCVector
#define wstring VCWString
#include "ECBase/ECString.h"
#undef wstring
#undef vector

class PathString : public std::wstring {
public:
    __forceinline PathString(const char* value, int) : std::wstring(value) {}
};

namespace std {
    wstring operator+(const wstring&, const wstring&);
    wstring operator+(const wstring&, const wchar_t*);
}

// The linked concatenation overloads take their left operand in ECX.
template<class Right>
struct Concatenate {
    typedef std::wstring (std::wstring::*Member)(Right) const;
    static __forceinline Member Call() {
        union {
            std::wstring (*function)(const std::wstring&, Right);
            Member member;
        } target;
        target.function = &std::operator+;
        return target.member;
    }
};

class ReplacementText : public std::wstring {
public:
    ReplacementText(const char* value) : std::wstring(value) {}
};
class String { public: ECBase::TlkECString ToLowerAscii() const; };
namespace ECResMan { class ResMan { public: char AddSource(const std::wstring*,bool,int,int,int,int,int); char ReleaseSource(const std::wstring*); }; ResMan* __cdecl Manager(); }
extern CTlkTable* g_tlkTable;
class AddInsManager { public: static bool __stdcall SetModuleTalkTable(const String*,int,bool); };
// FUNCTION: 0x005ED030
bool __stdcall AddInsManager::SetModuleTalkTable(const String* name,int priority,bool mount)
{
 bool result = false;
 ECBase::TlkECString lower = name->ToLowerAscii();
 reinterpret_cast<ECBase::ECString&>(lower).ReplaceAll((ECBase::ECString*)&ReplacementText(" "), (ECBase::ECString*)&ReplacementText(""));
 if (mount) {
  bool ok = ECResMan::Manager()->AddSource(&(((((((((std::wstring(L"ADDINS:").*Concatenate<const std::wstring&>::Call())(name->ToLowerAscii()).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("module", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("data", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("talktables", 0)).*Concatenate<const wchar_t*>::Call())(L"\\")), true, priority + 9000, 0, 0, 0, 0) == 1;
  if (!ok) ok = ECResMan::Manager()->AddSource(&(((((((((std::wstring(L"BUILD_ADDINS:").*Concatenate<const std::wstring&>::Call())(name->ToLowerAscii()).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("module", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("data", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("talktables", 0)).*Concatenate<const wchar_t*>::Call())(L"\\")), true, priority + 19000, 0, 0, 0, 0) == 1;
  if (ok) result = true;
  if (g_tlkTable->LoadTables(lower)) result |= true;
 } else {
  bool ok = ECResMan::Manager()->ReleaseSource(&(((((((((std::wstring(L"ADDINS:").*Concatenate<const std::wstring&>::Call())(name->ToLowerAscii()).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("module", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("data", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("talktables", 0)).*Concatenate<const wchar_t*>::Call())(L"\\"))) == 1;
  if (!ok) ok = ECResMan::Manager()->ReleaseSource(&(((((((((std::wstring(L"BUILD_ADDINS:").*Concatenate<const std::wstring&>::Call())(name->ToLowerAscii()).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("module", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("data", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const std::wstring&>::Call())(PathString("talktables", 0)).*Concatenate<const wchar_t*>::Call())(L"\\"))) == 1;
  if (ok) result = true;
  if (g_tlkTable->UnloadFile(lower)) result |= true;
 }
 return result;
}





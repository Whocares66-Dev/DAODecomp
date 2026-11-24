// CTlkTable uses the shared ABI layout, while ECString specializes the VC string.
#include "CTlkTable.h"
#define vector VCVector
#define wstring VCWString
#include "ECBase/ECString.h"
#undef wstring
#undef vector

class PathString : public ECBase::ECString {
public:
    __forceinline PathString(const char* value, int) : ECBase::ECString(value) {}
};

namespace std {
    wstring operator+(const wstring&, const wstring&);
    wstring operator+(const wstring&, const wchar_t*);
}

// The linked concatenation overloads take their left operand in ECX.
template<class Right>
struct Concatenate {
    typedef ECBase::ECString (ECBase::ECString::*Member)(Right) const;
    static __forceinline Member Call() {
        union {
            ECBase::ECString (*function)(const ECBase::ECString&, Right);
            Member member;
        } target;
        target.function = &std::operator+;
        return target.member;
    }
};

class ReplacementText : public ECBase::ECString {
public:
    ReplacementText(const char* value) : ECBase::ECString(value) {}
};
class String { public: ECBase::TlkECString ToLowerAscii() const; };
namespace ECResMan { class ResMan { public: char AddSource(const ECBase::ECString*,bool,int,int,int,int,int); char ReleaseSource(const ECBase::ECString*); }; ResMan* __cdecl Manager(); }
extern CTlkTable* g_tlkTable;
class AddInsManager { public: static bool __stdcall SetModuleTalkTable(const String*,int,bool); };
// FUNCTION: 0x005ED030
bool __stdcall AddInsManager::SetModuleTalkTable(const String* name,int priority,bool mount)
{
 bool result = false;
 ECBase::TlkECString lower = name->ToLowerAscii();
 reinterpret_cast<ECBase::ECString&>(lower).ReplaceAll((ECBase::ECString*)&ReplacementText(" "), (ECBase::ECString*)&ReplacementText(""));
 if (mount) {
  bool ok = ECResMan::Manager()->AddSource(&(((((((((ECBase::ECString(L"ADDINS:").*Concatenate<const ECBase::ECString&>::Call())(name->ToLowerAscii()).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("module", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("data", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("talktables", 0)).*Concatenate<const wchar_t*>::Call())(L"\\")), true, priority + 9000, 0, 0, 0, 0) == 1;
  if (!ok) ok = ECResMan::Manager()->AddSource(&(((((((((ECBase::ECString(L"BUILD_ADDINS:").*Concatenate<const ECBase::ECString&>::Call())(name->ToLowerAscii()).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("module", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("data", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("talktables", 0)).*Concatenate<const wchar_t*>::Call())(L"\\")), true, priority + 19000, 0, 0, 0, 0) == 1;
  if (ok) result = true;
  if (g_tlkTable->LoadTables(lower)) result |= true;
 } else {
  bool ok = ECResMan::Manager()->ReleaseSource(&(((((((((ECBase::ECString(L"ADDINS:").*Concatenate<const ECBase::ECString&>::Call())(name->ToLowerAscii()).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("module", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("data", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("talktables", 0)).*Concatenate<const wchar_t*>::Call())(L"\\"))) == 1;
  if (!ok) ok = ECResMan::Manager()->ReleaseSource(&(((((((((ECBase::ECString(L"BUILD_ADDINS:").*Concatenate<const ECBase::ECString&>::Call())(name->ToLowerAscii()).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("module", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("data", 0)).*Concatenate<const wchar_t*>::Call())(L"\\").*Concatenate<const ECBase::ECString&>::Call())(PathString("talktables", 0)).*Concatenate<const wchar_t*>::Call())(L"\\"))) == 1;
  if (ok) result = true;
  if (g_tlkTable->UnloadFile(lower)) result |= true;
 }
 return result;
}





#include <windows.h>
namespace std {
class wstring { public: int unk00; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned len, cap; wstring(const wchar_t*); ~wstring(); wstring operator+(const wstring&) const; };
}
class ScriptTransport { public:
 virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual std::wstring DescribeType(int);
};
class ScriptOwner { public: char pad[0x1968]; ScriptTransport* transport; };
class ScriptDebugger { public: ScriptOwner* owner; char pad[0x20]; std::wstring* typeTable; std::wstring GetTypeName(const std::wstring& type); };
// FUNCTION: 0x00A3E3A0
std::wstring ScriptDebugger::GetTypeName(const std::wstring& type) {
 char buf[3];
 if (type.len) {
  const wchar_t* s = type.cap >= 8 ? type.ptr : type.buf;
  WideCharToMultiByte(0,0,s,3,buf,3,0,0);
  if (buf[0]=='v') return std::wstring(L"void");
  if (buf[0]=='i') return std::wstring(L"int");
  if (buf[0]=='f') return std::wstring(L"float");
  if (buf[0]=='o') return std::wstring(L"object");
  if (buf[0]=='s') return std::wstring(L"string");
  if (buf[0]=='e') return owner->transport->DescribeType(buf[1]-'0');
  if (buf[0]=='t') {
   int idx = _wtoi((type.cap >= 8 ? type.ptr : type.buf)+1);
   return std::wstring(L"struct ") + typeTable[idx];
  }
 }
 return std::wstring(L"");
}


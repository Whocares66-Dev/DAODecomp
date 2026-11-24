#include <windows.h>
#include "ECBase/ECString.h"
class ScriptTransport { public:
 virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual ECBase::ECString DescribeType(int);
};
class ScriptOwner { public: char pad[0x1968]; ScriptTransport* transport; };
class ScriptDebugger { public: ScriptOwner* owner; char pad[0x20]; ECBase::ECString* typeTable; ECBase::ECString GetTypeName(const ECBase::ECString& type); };
// FUNCTION: 0x00A3E3A0
ECBase::ECString ScriptDebugger::GetTypeName(const ECBase::ECString& type) {
 char buf[3];
 if (type.size()) {
  WideCharToMultiByte(0,0,type.c_str(),3,buf,3,0,0);
  if (buf[0]=='v') return ECBase::ECString(L"void");
  if (buf[0]=='i') return ECBase::ECString(L"int");
  if (buf[0]=='f') return ECBase::ECString(L"float");
  if (buf[0]=='o') return ECBase::ECString(L"object");
  if (buf[0]=='s') return ECBase::ECString(L"string");
  if (buf[0]=='e') return owner->transport->DescribeType(buf[1]-'0');
  if (buf[0]=='t') {
   int idx = _wtoi(type.c_str()+1);
   return ECBase::ECString(L"struct ") + typeTable[idx];
  }
 }
 return ECBase::ECString(L"");
}

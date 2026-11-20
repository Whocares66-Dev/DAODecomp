#include <stdio.h>
#include <stdlib.h>
class FeslLogger {
public:
 virtual void f0();
 virtual char enabled(int,int,int);
 virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
 virtual void log(int,const char*,const char*,const char*,const char*);
};
extern FeslLogger* PTR_DAT_00bf1dec;
class FeslAssert {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void output(const char*);
 int unk4;
 void (__cdecl *unk8)(const char*,const char*,int);
 int FUN_00427630(const char*,const char*,int);
};
class FeslStatic { public: virtual ~FeslStatic(); };
__forceinline FeslLogger* logger() { static FeslStatic s; return PTR_DAT_00bf1dec; }
// Formats and reports an assertion, then invokes the optional callback.
// FUNCTION: 0x00427630
int FeslAssert::FUN_00427630(const char* a,const char* b,int c) {
 int buffer[96];
 sprintf((char*)buffer,"assert '%.128s' at %.128s:%ld failed\n",a,b,c);
 output((char*)buffer);
 if (logger()->enabled(6,0,0)) {
  logger()->log(c,"",b,a,a);
 }
 if (unk8) unk8(a,b,c);
 return 0;
}

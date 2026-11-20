struct Value { virtual void f0(); virtual int count(); virtual void* find(const char*); };
struct Stamp { __int64 time; int flag; };
struct Result { void FUN_00436EC0(Stamp*); };
struct Clock2 { virtual void f0(); virtual void f1(); virtual __int64 f2(); };
struct Clock1 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual Clock2* f10(); };
struct Root { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual Clock1* f18(); };
extern Root* DAT_00C1D9E4;
bool FUN_00436E80();
struct FeslObject { char pad[0x50]; Value value; void FUN_0043B390(); Result* FUN_0043B620(const char*); };
// Finds an entry and records its timestamp when enabled.
// FUNCTION: 0x0043B620
Result* FeslObject::FUN_0043B620(const char* name) {
 if (!name || !*name) return 0;
 if (value.count() <= 0) { FUN_0043B390(); return (Result*)value.find(name); }
 Result* result = (Result*)value.find(name);
 if (!result) { FUN_0043B390(); result = (Result*)value.find(name); }
 if (FUN_00436E80()) { Stamp stamp; stamp.time = DAT_00C1D9E4->f18()->f10()->f2(); stamp.flag = 1; result->FUN_00436EC0(&stamp); }
 return result;
}

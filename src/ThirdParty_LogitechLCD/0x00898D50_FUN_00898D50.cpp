#include <windows.h>
#include <vector>
struct CLCDBase { virtual void f0(); virtual void f1(); };
extern LONG DAT_00C3BBD4;
int FUN_00908F6F();
struct Settings { int data[10]; };
class CLCDManager {
public:
 char pad[0x74];
 std::vector<CLCDBase*> objects;
 char pad84[0x1c];
 const wchar_t* unkA0;
 int unkA4, unkA8, unkAC, unkB0, unkB4;
 void Initialize();
 int FUN_00898D50(const Settings*, int);
};
// Initializes each LCD object and installs default or supplied application settings.
// FUNCTION: 0x00898D50
int CLCDManager::FUN_00898D50(const Settings* p, int unused) {
 Initialize();
 for (std::vector<CLCDBase*>::iterator it = objects.begin(); it != objects.end(); ++it) {
  (*it)->f1();
 }
 if (InterlockedIncrement(&DAT_00C3BBD4) == 1 && FUN_00908F6F()) {
  InterlockedDecrement(&DAT_00C3BBD4); return 0x80004005;
 }
 unkA0 = L"My App"; unkA4 = 0; unkA8 = 0; unkB4 = -1;
 if (p) { *(Settings*)&unkA0 = *p; }
 return 0;
}

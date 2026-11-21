#include <windows.h>
#include <wchar.h>
namespace std { class wstring { public: void erase(unsigned, unsigned); void assign(const wchar_t*); }; }
namespace ECBase { class ECString { public: std::wstring text; void AssignUtf8(const char*); }; }
// FUNCTION: 0x004C2BF0
void ECBase::ECString::AssignUtf8(const char* s) {
 text.erase(0, -1);
 if (s && *s) {
  int len = (int)strlen(s);
  if (len > 0) {
   int count = MultiByteToWideChar(65001, 0, s, len, 0, 0);
   if (count > 0) {
    wchar_t* buf = new wchar_t[count + 1];
    if (buf) {
     wmemset(buf, 0, count + 1);
     if (MultiByteToWideChar(65001, 0, s, len, buf, count) > 0) text.assign(buf);
     delete[] buf;
    }
   }
  }
 }
}

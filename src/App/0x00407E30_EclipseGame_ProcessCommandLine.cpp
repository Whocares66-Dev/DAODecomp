#include <windows.h>
#include <wctype.h>
void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
 int unk0; union { wchar_t buf[8]; wchar_t* ptr; } data; unsigned size; unsigned capacity;
 const wchar_t* _Myptr() const { return 8 <= capacity ? data.ptr : data.buf; }
 const wchar_t& operator[](unsigned p) const { if (!(p <= size)) _invalid_parameter_noinfo(); return _Myptr()[p]; }
 wstring(); ~wstring(); unsigned find(wchar_t c, unsigned pos) const;
 wstring& append(unsigned count, wchar_t ch); wstring& operator=(const wstring&);
};
}
namespace ECBase { class ECString : public std::wstring { public:
 __forceinline unsigned GetLength() const { return size; }
 __forceinline wchar_t CharAt(unsigned p) const { if (p <= GetLength()) return std::wstring::operator[](p); return 0; }
 ECString Trim(const wchar_t* chars); }; }
extern wchar_t DAT_00ADEE0C[];
class EclipseGame { public: void ProcessCommandLineOption(ECBase::ECString*, std::wstring*, bool); void ProcessCommandLine(ECBase::ECString*, bool); };
// FUNCTION: 0x00407E30
void EclipseGame::ProcessCommandLine(ECBase::ECString* commandLine, bool applyDirs) {
 unsigned end = commandLine->size;
 unsigned p = 0;
 do {
  p = commandLine->find(L'-', p);
  if (p == 0xffffffff) return;
  {
   ECBase::ECString key;
   ECBase::ECString value;
   ++p;
   while (p != end) {
    if (!iswalnum(commandLine->CharAt(p))) {
     if (p != end && commandLine->CharAt(p) == L'=') {
      ++p;
      while (p != end && !(commandLine->CharAt(p) == L'-')) {
       value.append(1, commandLine->CharAt(p));
       ++p;
      }
      value = value.Trim(DAT_00ADEE0C);
     }
     break;
    }
    key.append(1, commandLine->CharAt(p));
    ++p;
   }
   ProcessCommandLineOption(&key, &value, applyDirs);
  }
 } while (p != 0xffffffff && p != end);
}

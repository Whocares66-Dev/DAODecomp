#include <sstream>
#include "ECBase/ECString.h"
#include <windows.h>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

// From src/Data/0x004B19E0_ParseUIntFromWString.cpp
// FUNCTION: 0x004B19E0
void ParseUIntFromWString(const ECBase::ECString &text, unsigned int *value) {
  std::wstringstream stream;
  text.WriteTo(stream);
  stream >> *value;
}

// From src/Data/0x004B1A90_FormatUIntToWString.cpp
typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>,
                                std::allocator<wchar_t> >
    WStringStream;

class String {
public:
  int unk0;
  int buf[4];
  int length;
  unsigned capacity;
  static void IntToText(int *value, void *out);
};

struct IntToTextFrame {
  int ssStorage[0x15];
  int iosStorage[13];
  __forceinline IntToTextFrame() {
    ((WStringStream *)ssStorage)
        ->std::basic_stringstream<wchar_t, std::char_traits<wchar_t>,
                                  std::allocator<wchar_t> >::
            basic_stringstream((std::ios_base::openmode)3);
  }
  __forceinline ~IntToTextFrame() {
    ((WStringStream *)ssStorage)->WStringStream::~basic_stringstream();
    ((std::ios_base *)iosStorage)->std::ios_base::~ios_base();
  }
};

// FUNCTION: 0x004B1A90
void FormatUIntToWString(int *value, void *out) {
  IntToTextFrame f;
  ((std::basic_ostream<wchar_t, std::char_traits<wchar_t> > *)&f.ssStorage[2])
      ->operator<<((long)*value);
  ((ECBase::ECString *)out)
      ->Assign(((WStringStream *)f.ssStorage)->str().c_str());
}

// From src/Data/0x005C7350_IntegerToECString.cpp
// FUNCTION: 0x005C7350
void IntegerToECString(int value, ECBase::ECString *out) {
  std::wstringstream stream;
  stream << (unsigned __int64)(__int64)value;
  out->Assign(stream.str().c_str());
}

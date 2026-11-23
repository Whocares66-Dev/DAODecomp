#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

#include <sstream>
typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > WStringStream;

class String {
public:
    int unk0;
    int buf[4];
    int length;
    unsigned capacity;
    static void IntToText(int* value, void* out);
};

struct IntToTextFrame {
    int ssStorage[0x15];
    int iosStorage[13];
    __forceinline IntToTextFrame() {
        ((WStringStream*)ssStorage)->std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_stringstream((std::ios_base::openmode)3);
    }
    __forceinline ~IntToTextFrame() {
        ((WStringStream*)ssStorage)->WStringStream::~basic_stringstream();
        ((std::ios_base*)iosStorage)->std::ios_base::~ios_base();
    }
};

// FUNCTION: 0x004B1A90
void FormatUIntToWString(int* value, void* out)
{
    IntToTextFrame f;
    ((std::basic_ostream<wchar_t, std::char_traits<wchar_t> >*)&f.ssStorage[2])->operator<<((long)*value);
    ((ECBase::ECString*)out)->Assign(((WStringStream*)f.ssStorage)->str().c_str());
}

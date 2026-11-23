#include "ECBase/ECString.h"
#include <sstream>

namespace std {
    template<> basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_stringstream(ios_base::openmode);
    template<> basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_stringstream();
    template<> wstring basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::str() const;
    template<> basic_ostream<wchar_t, char_traits<wchar_t> >& basic_ostream<wchar_t, char_traits<wchar_t> >::operator<<(long);
}

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > WStringStream;

class String {
public:
    int unk0;
    int buf[4];
    int length;
    unsigned capacity;
    static void IntToText(int* value, void* out);
};

// FUNCTION: 0x00413220
void String::IntToText(int* value, void* out)
{
    WStringStream f(3);
    f.operator<<((long)*value);
    ((ECBase::ECString*)out)->Assign(f.str().c_str());
}

#include <sstream>
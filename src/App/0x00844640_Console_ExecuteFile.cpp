// Keep the Resources string declaration distinct from ECString's native STL base.
#define ECString ResourceECString
#include "Resources.h"
#undef ECString
#define wstring NativeWString
#include "ECBase/ECString.h"
#include <vector>
#undef wstring

#include <sstream>
namespace std {
template<> class vector<wstring, allocator<wstring> > {
public:
    int unk0;
    wstring* first;
    wstring* last;
    wstring* end;
    vector(unsigned int count);
    ~vector();
};
template<> class basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    int pad[0x88 / 4];
    basic_stringstream();
    ~basic_stringstream();
};
}

extern const wchar_t DAT_00AF0CA4[];
extern const wchar_t DAT_00B2B224[];
extern const wchar_t DAT_00B2B22C[];
extern const wchar_t DAT_00B2B1F0[];
extern const wchar_t DAT_00B2B1B8[];
extern int DAT_00AF046C;

namespace ECBase {
template<class T> class ECDynArray {
public:
    static std::wstring s_default;
};
}

class Core {
public:
    template<class T> T* VectorAtOrEmpty(unsigned int index);
};

class WideStringStream {
public:
    void* ResetWideStringStream(std::wstring s);
};

namespace Console {
class Console {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5(void* stream, int flag);
    static void* Get();
};
const wchar_t* ExecuteFile(const wchar_t* args);
}

// FUNCTION: 0x00844640
namespace Console {
const wchar_t* ExecuteFile(const wchar_t* args)
{
    union { unsigned int quiet; unsigned char quietByte; };
    std::wstring src(args);
    std::vector<std::wstring> parts(0);
    ((ECBase::ECString*)&src)->Split((void*)DAT_00AF0CA4, &parts);
    std::wstring* first = parts.first;
    if (first != 0) {
        unsigned int n = parts.last - first;
        if (n != 0) {
            std::wstring* p = (n > 0) ? first : &ECBase::ECDynArray<ECBase::ECString>::s_default;
            std::wstring name(*p);
            name.append(DAT_00B2B22C);
            quietByte = 0;
            if (parts.first != 0 && (n = parts.last - parts.first) > 1) {
                std::wstring arg(*((Core*)&parts)->VectorAtOrEmpty<std::wstring>(1));
                if (((ECBase::ECString*)&arg)->operator==(DAT_00B2B224)) {
                    quietByte = 1;
                }
            }
            Resources res = Resources::Find(&name, DAT_00AF046C);
            if (res.resource != 0) {
                ECBase::ECString text((const char*)res.Data(), res.Size());
                std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
                ((WideStringStream*)&ss)->ResetWideStringStream(*(std::wstring*)&text);
                ((::Console::Console*)::Console::Console::Get())->vfunction5(&ss, quiet);
                return DAT_00B2B1F0;
            }
        }
    }
    return DAT_00B2B1B8;
}
}



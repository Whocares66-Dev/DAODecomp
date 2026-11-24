// Keep the Resources string declaration distinct from ECString's native STL base.
#include "Resources.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WideStringStream.h"

extern const wchar_t DAT_00AF0CA4[];
extern const wchar_t DAT_00B2B224[];
extern const wchar_t DAT_00B2B22C[];
extern const wchar_t DAT_00B2B1F0[];
extern const wchar_t DAT_00B2B1B8[];
extern int DAT_00AF046C;

class Core {
public:
    template<class T> T* VectorAtOrEmpty(unsigned int index);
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
    ECBase::ECString src(args);
    ECBase::ECDynArray<ECBase::ECString> parts(0);
    ((ECBase::ECString*)&src)->Split((void*)DAT_00AF0CA4, &parts);
    {
        unsigned int n = parts.size();
        if (n != 0) {
            ECBase::ECString name(parts[0]);
            name.append(DAT_00B2B22C);
            quietByte = 0;
            if (parts.size() > 1) {
                ECBase::ECString arg(*((Core*)&parts)->VectorAtOrEmpty<ECBase::ECString>(1));
                if (((ECBase::ECString*)&arg)->operator==(DAT_00B2B224)) {
                    quietByte = 1;
                }
            }
            Resources res = Resources::Find(&name, DAT_00AF046C);
            if (res.resource != 0) {
                ECBase::ECString text((const char*)res.Data(), res.Size());
                WideStringStream ss;
                ss.ResetWideStringStream(text);
                ((::Console::Console*)::Console::Console::Get())->vfunction5(&ss, quiet);
                return DAT_00B2B1F0;
            }
        }
    }
    return DAT_00B2B1B8;
}
}



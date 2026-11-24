#include <windows.h>
#include <string>
#include <map>

namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string();
}

// The image-text header still provides its own layout for the library types.
#include "ECFileAccess/FileAccess.h"
#define std ImageTextTypes
#include "ECFileAccess/ImageTextInfo.h"
#undef std

namespace ECFileAccess {
class JPGFileAccess : public FileAccess {
public:
    virtual ~JPGFileAccess();
    unsigned char isDragonAgeImage;
    char pad1[0x4C - 0x49];
    ImageTextInfo imageText;
    std::wstring name;
};
}

// FUNCTION: 0x00495990
ECFileAccess::JPGFileAccess::~JPGFileAccess()
{
    typedef std::map<std::wstring, std::wstring> TextMap;
    reinterpret_cast<TextMap&>(imageText.entries).clear();
}

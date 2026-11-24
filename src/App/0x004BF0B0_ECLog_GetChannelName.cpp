#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace ECBase {
namespace ECString {
void Format(void* dest, unsigned short* format, ...);
}
}

class ECLog {
public:
    static std::wstring __stdcall GetChannelName(unsigned int id);
    static const wchar_t* s_channelNames[0x30];
};

// FUNCTION: 0x004BF0B0
std::wstring __stdcall ECLog::GetChannelName(unsigned int id)
{
    if (id < 0x30) {
        return std::wstring(s_channelNames[id]);
    }
    std::wstring buf;
    ECBase::ECString::Format(&buf, (unsigned short*)L"%d", id);
    return std::wstring(buf);
}

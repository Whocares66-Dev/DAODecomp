namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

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

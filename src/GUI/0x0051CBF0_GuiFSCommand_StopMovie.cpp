#include "StopMovieMessage.h"  // verified class header (tools/adopt.py)
// Keep the header's opaque string declaration separate from the VC8 alias.
#define wstring VC8WString
#include <xstring>
#undef wstring
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    basic_string(const char* text);
    ~basic_string();
    void operator=(const basic_string& other);
    wchar_t buf[8];
    unsigned unk10;
    unsigned size;
    unsigned capacity;
};
}
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > MovieString;

namespace Messages {
void Post(void* message, void* receiver);
}

extern int g_scaleformManager;

class GuiFSCommand {
public:
    static void StopMovie(const std::wstring& fallback, const char* name);
};

// FUNCTION: 0x0051CBF0
void GuiFSCommand::StopMovie(const std::wstring& fallback, const char* name)
{
    MovieString local(name);
    if (local.size == 0) {
        local = reinterpret_cast<const MovieString&>(fallback);
    }
    void* message = new StopMovieMessage(reinterpret_cast<const std::wstring&>(local));
    Messages::Post(message, (void*)g_scaleformManager);
}

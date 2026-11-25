#include "GUI/GUILogin.h"
#include "GUTF8Util.h"

// out of line in the exe (0x004C3F90, the pool string's resize)
template<> void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(size_type count);

// FUNCTION: 0x0061B760
void GUI::GUILogin::SetTOSText(void* text) {
    int len = GUTF8Util::GetLength((const char*)text, -1);
    ECBase::ECString s;
    s.resize(len);
    GUTF8Util::DecodeString((wchar_t*)s.c_str(), (const char*)text, -1);
    s230.Set(s);
    b278.Set(true);
}

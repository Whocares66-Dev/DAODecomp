#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


#include "EclipseGame.h"

// FUNCTION: 0x005DD800
ECBase::ECString EclipseGame::GetLocaleOverride()
{
    return locale;
}

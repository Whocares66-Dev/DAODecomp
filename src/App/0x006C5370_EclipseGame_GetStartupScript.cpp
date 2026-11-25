#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


#include "EclipseGame.h"

// FUNCTION: 0x006C5370
ECBase::ECString EclipseGame::GetStartupScript()
{
    return startupScript;
}

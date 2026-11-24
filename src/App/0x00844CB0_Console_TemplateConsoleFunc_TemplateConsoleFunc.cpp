#include "Console/TemplateConsoleFunc.h"

// FUNCTION: 0x00844CB0
template<>
Console::TemplateConsoleFunc<const wchar_t* (*)(const wchar_t*)>::TemplateConsoleFunc(
    const ECBase::ECString& name, const wchar_t* (*function)(const wchar_t*), bool flag)
    : ConsoleFunc(name)
{
    this->flag = flag;
    this->function = function;
}

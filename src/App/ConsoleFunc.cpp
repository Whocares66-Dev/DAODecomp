// The original translation unit of the object 0x00844BF0..0x00844EB0 (ConsoleFunc & TemplateConsoleFunc).
#include "PCH/AppPCH.h"
#include "Console/ConsoleFunc.h"
#include "Console/TemplateConsoleFunc.h"
#include "Multithreading/Mutex.h"

namespace Console
{
typedef const wchar_t *(*WideCommand)(const wchar_t *);

// FUNCTION: 0x00AD3910 `dynamic initializer for 'Console::TemplateConsoleFunc<wchar_t const * (__cdecl*)(wchar_t const *)>::s_result''
// FUNCTION: 0x00AD8AD0 `dynamic atexit destructor for 'Console::TemplateConsoleFunc<wchar_t const * (__cdecl*)(wchar_t const *)>::s_result''
template <> ECBase::ECString TemplateConsoleFunc<WideCommand>::s_result = ECBase::ECString();

// FUNCTION: 0x00844BF0
template <> ECBase::ECString *TemplateConsoleFunc<WideCommand>::ExecuteNoArguments()
{
    s_result.Assign(L"");
    return &s_result;
}

} // namespace Console

// From src/App/0x00844C10_Console_ConsoleFunc_ConsoleFunc.cpp
// FUNCTION: 0x00844C10
Console::ConsoleFunc::ConsoleFunc(const ECBase::ECString &name)
{
    this->name = name;
}

namespace Console
{
// FUNCTION: 0x00844CB0
template <>
TemplateConsoleFunc<WideCommand>::TemplateConsoleFunc(const ECBase::ECString &name, WideCommand function, bool flag)
    : ConsoleFunc(name)
{
    this->flag = flag;
    this->function = function;
}

// FUNCTION: 0x00844CE0
template <> TemplateConsoleFunc<WideCommand>::~TemplateConsoleFunc()
{
}

// FUNCTION: 0x00844D10
template <>
TemplateConsoleFunc<WideCommand> *TemplateConsoleFunc<WideCommand>::Create(const ECBase::ECString &name,
                                                                           WideCommand function)
{
    return new TemplateConsoleFunc(name, function, false);
}

// FUNCTION: 0x00844D80
template <> ECBase::ECString *TemplateConsoleFunc<WideCommand>::Execute(ECBase::ECString *args)
{
    ECBase::ECString &arguments = *args;
    ECBase::ECString qualifiedName;
    qualifiedName = GetName() + L"." + arguments;
    const wchar_t *result = function(arguments.c_str());
    if (result == 0)
    {
        s_result = ECBase::ECString(L"");
    }
    else
    {
        s_result.Assign(result);
    }
    return &s_result;
}

} // namespace Console

// FUNCTION: 0x00AD3930 `dynamic initializer for 's_consoleMutex''
// FUNCTION: 0x00AD8AE0 `dynamic atexit destructor for 's_consoleMutex''
static Multithreading::Mutex s_consoleMutex(1, 0);

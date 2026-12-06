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
template <> ECBase::ECString TemplateConsoleFunc<WideCommand>::s_result;

// FUNCTION: 0x00844BF0
template <> void *TemplateConsoleFunc<WideCommand>::ExecuteNoArguments()
{
    s_result.Assign(L"");
    return &s_result;
}

} // namespace Console

// From src/App/0x00844C10_Console_ConsoleFunc_ConsoleFunc.cpp
// FUNCTION: 0x00844C10
Console::ConsoleFunc::ConsoleFunc(const ECBase::ECString &name)
{
    unk4 = name;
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

} // namespace Console

// From src/App/0x00844CE0_Console_ConsoleFunc_ConsoleFunc.cpp
// FUNCTION: 0x00844CE0
Console::ConsoleFunc::~ConsoleFunc()
{
}

namespace Console
{
template <> TemplateConsoleFunc<WideCommand>::~TemplateConsoleFunc()
{
}

// FUNCTION: 0x00844D10
template <> void *TemplateConsoleFunc<WideCommand>::Create(const wchar_t *name, WideCommand function)
{
    // The factory's name argument points to the engine string passed to
    // AddFunction.
    const ECBase::ECString &commandName = *reinterpret_cast<const ECBase::ECString *>(name);
    return new TemplateConsoleFunc(commandName, function, false);
}

// FUNCTION: 0x00844D80
template <> void *TemplateConsoleFunc<WideCommand>::Execute(void *args)
{
    ECBase::ECString &arguments = *static_cast<ECBase::ECString *>(args);
    ECBase::ECString qualifiedName;
    qualifiedName = vf0C() + L"." + arguments;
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

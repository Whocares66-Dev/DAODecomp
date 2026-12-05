#pragma once
#include <string>
#include "Console/ConsoleFunc.h"
#include "ECBase/ECString.h"

namespace Console
{
// A console command bound to a free function of type T. Instance seen: T =
// const wchar_t* (*)(const wchar_t*), vftable 0x00B2B274: ExecuteNoArguments
// 0x00844BF0, Execute 0x00844D80, scalar deleting destructor 0x00844CF0, then
// ConsoleFunc's slot 3. Constructor 0x00844CB0 (ConsoleFunc(name), then +0x20
// function, +0x24 flag); Create 0x00844D10 (new, flag false).
template <class T> class TemplateConsoleFunc : public ConsoleFunc
{
  public:
    TemplateConsoleFunc(const ECBase::ECString &name, T function, bool flag);
    virtual void *ExecuteNoArguments(); // slot 0
    virtual void *Execute(void *args);  // slot 1
    virtual ~TemplateConsoleFunc();     // slot 2
    static void *Create(const wchar_t *name, T function);
    static ECBase::ECString s_result;
    T function; // +0x20
    bool flag;  // +0x24
};
template <class T> ECBase::ECString TemplateConsoleFunc<T>::s_result;

bool AddTemplateFunction(const wchar_t *(*func)(const wchar_t *), const ECBase::ECString &name);

struct TemplateFunctionRegistrar
{
    __forceinline TemplateFunctionRegistrar(const wchar_t *(*func)(const wchar_t *), const ECBase::ECString &name)
    {
        AddTemplateFunction(func, name);
    }
};
} // namespace Console

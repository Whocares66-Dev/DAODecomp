// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include <stdarg.h>
#include <string.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

template <> void GASEnvironment::Push<bool>(const bool &val);
template <> void GASEnvironment::Push<double>(const double &val);
template <> void GASEnvironment::Push<GASString>(const GASString &val);

// Parses invocation arguments, reverses them on the stack, invokes the target,
// and pops them.
// From src/ThirdParty_Scaleform/0x009376C0_FUN_009376C0.cpp
// FUNCTION: 0x009376C0
bool GAS_InvokeParsed(const GASValue &method, GASValue *presult, GASObjectInterface *pthisPtr, GASEnvironment *penv,
                      const char *pmethodArgFmt, va_list args, const char *pmethodName)
{
    UInt nargs = 0;
    double number;

    if (pmethodArgFmt)
    {
        const int base = penv->GetTopIndex();
        const char *p = pmethodArgFmt;
        char c = *p++;
        while (c)
        {
            if (c == '%')
            {
                c = *p++;
                if (c == 'd')
                {
                    penv->Push(va_arg(args, int));
                }
                else if (c == 'u')
                {
                    penv->Push(GASValue());
                }
                else if (c == 'n')
                {
                    penv->Push(GASValue::NULLTYPE);
                }
                else if (c == 'b')
                {
                    penv->Push(va_arg(args, int) != 0);
                }
                else if (c == 'f')
                {
                    number = va_arg(args, double);
                    penv->Push(number);
                }
                else if (c == 'h')
                {
                    c = *p++;
                    if (c == 'f')
                    {
                        number = va_arg(args, double);
                        penv->Push(number);
                    }
                    else
                    {
                        penv->LogScriptError("Error: InvokeParsed('%s','%s') - invalid format '%%h%c'\n", pmethodName,
                                             pmethodArgFmt, c);
                    }
                }
                else if (c == 's')
                {
                    penv->Push(penv->CreateString(va_arg(args, const char *)));
                }
                else if (c == 'l')
                {
                    c = *p++;
                    if (c == 's')
                    {
                        penv->Push(penv->CreateString(va_arg(args, const wchar_t *)));
                    }
                    else
                    {
                        penv->LogScriptError("Error: InvokeParsed('%s','%s') - invalid format '%%l%c'\n", pmethodName,
                                             pmethodArgFmt, c);
                    }
                }
                else
                {
                    penv->LogScriptError("Error: InvokeParsed('%s','%s') - invalid format '%%%c'\n", pmethodName,
                                         pmethodArgFmt, c);
                }
            }
            else
            {
                penv->LogScriptError("Error: InvokeParsed('%s','%s') - invalid char '%c'\n", pmethodName, pmethodArgFmt,
                                     c);
            }
            while (*p && (*p == ' ' || *p == '\t' || *p == ','))
                ++p;
            c = *p++;
        }

        nargs = (UInt)(penv->GetTopIndex() - base);
        int half = (int)nargs >> 1;
        UInt low = 0, high = nargs;
        for (int i = 0; i < half; ++i, ++low, --high)
        {
            GASValue &last = penv->Bottom(base + high);
            _ReadWriteBarrier();
            GASValue &first = penv->Bottom(base + low + 1);
            GASValue tmp(first);
            first = last;
            last = tmp;
        }
    }

    int top = penv->GetTopIndex();
    bool invoked = GAS_Invoke(method, presult, pthisPtr, penv, nargs, top, pmethodName);
    penv->Drop(nargs);
    return invoked;
}

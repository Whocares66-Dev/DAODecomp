// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include <new>
#include "gfx/GFxAction.h"
#include "gfx/GASUnknown_00930C00.h"
#include "Math/VectorUA4f.h"
#include <stdarg.h>
#include <string.h>
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxRandom.h"
// The constructor is inline; its out-of-line copy is emitted here.
#pragma inline_depth(0)

GASActionBuffer *ForceEmit_GASActionBuffer(void *mem, GASStringContext *psc, GASActionBufferData *data)
{
    return ::new (mem) GASActionBuffer(psc, data);
}

#pragma inline_depth()

// FUNCTION: 0x00930C00
GASUnknown_00930C00::GASUnknown_00930C00(GASEnvironment *env, GFxActionLogger *logger)
    : pEnv(env), pOldLogger(env->GetASLogger())
{
    env->SetASLogger(logger);
}

// Restores the saved ActionScript logger on the environment.
// FUNCTION: 0x00930C20
GASUnknown_00930C00::~GASUnknown_00930C00()
{
    pEnv->SetASLogger(pOldLogger);
}

template <> void GASEnvironment::Push<bool>(const bool &val);

template <> void GASEnvironment::Push<double>(const double &val);

template <> void GASEnvironment::Push<GASString>(const GASString &val);

// FUNCTION: 0x00931890
UInt32 GAS_GetRandomNumber(GFxMovieRoot *proot)
{
    struct StringData
    {
        UPInt Size;
        UPInt BuffSize;
        volatile SInt32 RefCount;
        char Data[1];
    };
    struct TestStream : public GFxState
    {
        UInt32 TestStatus;
        virtual void GetParameter(const char *paramName, GFxString *pstr) = 0;
        virtual void SetParameter(const char *paramName, const char *pstr) = 0;
    };
    char buf[64];
    TestStream *ts = static_cast<TestStream *>(proot->GetStateAddRef(static_cast<GFxState::StateType>(32)));
    if (ts)
    {
        ts->Release();
        if (!ts->TestStatus)
        {
            UInt32 res = GFxRandom::NextRandom();
            gfc_sprintf(buf, sizeof(buf), "%d", res);
            ts->SetParameter("random", buf);
            return res;
        }
        StringData *strData;
        ::new (&strData) GFxString();
        ts->GetParameter("random", reinterpret_cast<GFxString *>(&strData));
        UInt32 res = strtoul(strData->Data, NULL, 10);
        StringData *ptr = strData;
        if (GAtomicOps<SInt32>::ExchangeAdd_NoSync(&ptr->RefCount, -1) - 1)
            return res;
        GFREE(ptr);
        return res;
    }
    return GFxRandom::NextRandom();
}

// FUNCTION: 0x00934B50 std::garray<GASUnknown_00934B50>::resize_impl
template void GTL::garray<GASUnknown_00934B50>::resize_impl(UPInt);

// Reads the constant pool (ActionConstantPool) at startPc into Dictionary, once per buffer.
// From src/ThirdParty_Scaleform/0x00935F40_FUN_00935F40.cpp
// FUNCTION: 0x00935F40
void GASActionBuffer::ProcessDeclDict(GASStringContext *psc, UInt startPc, UInt stopPc, GFxActionLogger &logger)
{
    const UByte *buffer = GetBufferPtr();
    if (DeclDictProcessedAt == (int)startPc)
        return;
    if (DeclDictProcessedAt != -1)
    {
        if (logger.IsVerboseActionErrors())
            logger.LogScriptError("Error: ProcessDeclDict(%d, %d) - DeclDict was already processed at %d\n", startPc,
                                  stopPc, DeclDictProcessedAt);
        return;
    }
    DeclDictProcessedAt = startPc;
    UInt count = buffer[startPc + 3] | (buffer[startPc + 4] << 8);
    UInt i = startPc + 2;
    Dictionary.resize(count);
    for (UInt ct = 0; ct < count; ct++)
    {
        Dictionary[ct] = psc->CreateString((const char *)&buffer[i + 3]);
        while (buffer[i + 3])
        {
            if (i >= stopPc)
            {
                if (logger.IsVerboseActionErrors())
                    logger.LogScriptError("Error: Action buffer dict length exceeded\n");
                for (; ct < count; ct++)
                    Dictionary[ct] = psc->CreateString("<invalid>");
                return;
            }
            i++;
        }
        i++;
    }
}

// FUNCTION: 0x00936110
void GASEnvironment::UnwindTryBlocks(UInt pc, int *ptryBlocksCount)
{
    int n = *ptryBlocksCount;
    if (n > 0)
    {
        for (; unkB4.size() > 0 && n >= 0; --n)
        {
            const GASUnknown_00934B50 &tb = unkB4[unkB4.size() - 1];
            if (pc >= (UInt)tb.StartPc &&
                pc < tb.StartPc + (UInt)(UInt16)(tb.pActionData[1] | (tb.pActionData[2] << 8)))
                return;
            --(*ptryBlocksCount);
            unkB4.resize(unkB4.size() - 1);
        }
    }
}

// FUNCTION: 0x00936190
GASUnknown_00934B50 GASEnvironment::PopTryBlock()
{
    const UPInt size = unkB4.size();
    GASUnknown_00934B50 block = unkB4[size - 1];
    unkB4.resize(size - 1);
    return block;
}

// GASEnvironment::RecursionGuardHash's container::remove_alt<const void *>. Written on the real template
// (`template void GASEnvironment::RecursionGuardHash::container::remove_alt<const void *>(const void *const &);`)
// it compiles to the same bytes, but its entry copy (ghashset_entry's copy constructor) is folded into
// 0x00933D70, which the address library names only Math::Vector4f's copy constructor; the local form below
// keeps that name until the library records the fold.
struct RecursionGuardTable
{
    int count;
    unsigned mask;
    Math::VectorUA4f entries[1];
};

struct RecursionGuardSet
{
    RecursionGuardTable *table;
    void FUN_009364A0(const unsigned *key);
};

// From src/ThirdParty_Scaleform/0x009364A0_FUN_009364A0.cpp
// FUNCTION: 0x009364A0
void RecursionGuardSet::FUN_009364A0(const unsigned *key)
{
    RecursionGuardTable *t = table;
    if (!t)
        return;
    unsigned mask = t->mask;
    unsigned hash = *key;
    unsigned current = hash & mask;

    Math::VectorUA4f *entry = &t->entries[current];
    if (reinterpret_cast<int &>(entry->x) == -2 || (reinterpret_cast<int &>(entry->y) & mask) != current)
        return;
    unsigned index = current;
    int previous = -1;

    while ((reinterpret_cast<int &>(entry->y) & mask) != index || reinterpret_cast<int &>(entry->y) != hash)
    {
        previous = current;
        current = reinterpret_cast<int &>(entry->x);
        if (current == -1)
            return;
        entry = &t->entries[current];
    }
    if (index == current)
    {
        if (reinterpret_cast<int &>(entry->x) != -1)
        {
            Math::VectorUA4f *src = &t->entries[reinterpret_cast<int &>(entry->x)];
            reinterpret_cast<int &>(entry->x) = -2;
            entry->VectorUA4f::VectorUA4f(src);
            entry = src;
        }
    }
    else
    {
        reinterpret_cast<int &>(t->entries[previous].x) = reinterpret_cast<int &>(entry->x);
    }
    reinterpret_cast<int &>(entry->x) = -2;
    --table->count;
}

// FUNCTION: 0x00937660 GASActionBuffer::GASActionBuffer

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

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

// Executes an action buffer using a temporary with-stack and frees its buffer.
// From src/ThirdParty_Scaleform/0x00943160_FUN_00943160.cpp
// FUNCTION: 0x00943160
void GASActionBuffer::Execute(GASEnvironment *penv)
{
    GTL::garray<GASWithStackEntry> withStack;
    Execute(penv, 0, (int)pBufferData->GetLength(), 0, withStack, ExecuteType(0));
}

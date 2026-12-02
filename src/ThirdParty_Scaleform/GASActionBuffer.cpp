// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include <new>
#include "gfx/GFxAction.h"

// The constructor is inline; its out-of-line copy is emitted here.
#pragma inline_depth(0)
GASActionBuffer *ForceEmit_GASActionBuffer(void *mem, GASStringContext *psc, GASActionBufferData *data)
{
    return ::new (mem) GASActionBuffer(psc, data);
}
#pragma inline_depth()

// FUNCTION: 0x00937660 GASActionBuffer::GASActionBuffer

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

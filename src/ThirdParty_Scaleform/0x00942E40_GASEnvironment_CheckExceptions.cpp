// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace {
struct TryData
{
    const UByte* pData;
    __forceinline TryData(const UByte* p) : pData(p) {}
    __forceinline bool HasCatch() const { return (pData[0] & 1) != 0; }
    __forceinline bool HasFinally() const { return (pData[0] & 2) != 0; }
    __forceinline bool CatchInRegister() const { return (pData[0] & 4) != 0; }
    __forceinline UInt16 GetTrySize() const { return UInt16(pData[1] | (pData[2] << 8)); }
    __forceinline UInt16 GetCatchSize() const { return UInt16(pData[3] | (pData[4] << 8)); }
    __forceinline UInt16 GetFinallySize() const { return UInt16(pData[5] | (pData[6] << 8)); }
    __forceinline UInt GetCatchRegister() const { return (HasCatch() && CatchInRegister()) ? UInt(pData[7]) : ~0u; }
};
}

static __forceinline void SetLocalReg(GASEnvironment* env, UInt reg, const GASValue& val)
{
    *env->LocalRegisterPtr(reg) = val;
}

static inline GASString GetCatchName(const TryData& td, GASEnvironment* penv)
{
    GASString name(penv->GetBuiltin(GASBuiltin_empty_));
    if (td.HasCatch() && !td.CatchInRegister())
        name = penv->CreateString((const char*)(td.pData + 7));
    return name;
}

// FUNCTION: 0x00942E40
int GASEnvironment::CheckExceptions(GASActionBuffer* pactionBuffer, int pc, int* ptryBlocksCount, GASValue* retval, const GTL::garray<GASWithStackEntry>& initialWithStack, GASActionBuffer::ExecuteType execType)
{
    bool caught;
    do
    {
        caught = false;
        if (!unkC0.IsSet())
            return pc;

        int n = *ptryBlocksCount;
        while (n > 0 && !caught)
        {
            GASUnknown_00934B50 tb = PopTryBlock();
            --(*ptryBlocksCount);

            UInt topIdx = (UInt)GetTopIndex();
            if (topIdx > (UInt)tb.unk8)
                Drop(topIdx - (UInt)tb.unk8);

            TryData td((const UByte*)tb.unk0);
            int tryStart;
            if (td.HasCatch())
            {
                UInt savedFrameTop = 0;
                GASValue* pexc;
                if (td.CatchInRegister())
                {
                    pexc = &unkC0;
                    SetLocalReg(this, td.GetCatchRegister(), *pexc);
                }
                else
                {
                    savedFrameTop = GetLocalFrameTop();
                    GPtr<GASLocalFrame> prevFrame = GetTopLocalFrame(0);
                    GPtr<GASLocalFrame> newFrame = CreateNewLocalFrame();
                    newFrame->PrevFrame = prevFrame;
                    GASString varName(GetCatchName(td, this));
                    pexc = &unkC0;
                    SetLocal(varName, *pexc);
                }
                pexc->SetUnset();
                tryStart = tb.unk4;
                unkD4 = 0;
                pactionBuffer->Execute(this, tryStart + td.GetTrySize(), td.GetCatchSize(), retval, initialWithStack, execType);
                caught = true;
                UInt finallySize = td.GetFinallySize();
                UInt trySize = td.GetTrySize();
                UInt catchSize = td.GetCatchSize();
                pc = finallySize + tryStart + trySize + catchSize;
                if (td.CatchInRegister())
                {
                    GASValue undefinedValue;
                    _ReadWriteBarrier();
                    *LocalRegisterPtr(td.GetCatchRegister()) = undefinedValue;
                }
                else
                {
                    SetLocalFrameTop(savedFrameTop);
                }
            }
            else
            {
                tryStart = tb.unk4;
            }
            if (td.HasFinally())
            {
                UInt start = tryStart + td.GetTrySize() + td.GetCatchSize();
                unkD4 = 1;
                pactionBuffer->Execute(this, start, td.GetFinallySize(), retval, initialWithStack, execType);
                unkD4 = 0;
            }
            --n;
        }
    } while (caught);
    return (int)pactionBuffer->GetLength();
}

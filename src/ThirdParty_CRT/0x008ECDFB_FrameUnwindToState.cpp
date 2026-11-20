#include <windows.h>

struct _ptiddata_stub { char pad[0x90]; int _ProcessingThrow; };
extern "C" _ptiddata_stub* __cdecl _getptd();
void __cdecl _inconsistency();
extern "C" void __stdcall _CallSettingFrame(void* funclet, void* pRN, unsigned long n);
int __cdecl __FrameUnwindFilter(EXCEPTION_POINTERS* p);

struct UnwindMapEntry { int toState; void* action; };
struct FuncInfo { unsigned magic; int maxState; UnwindMapEntry* pUnwindMap; };
struct EHRegistrationNode { void* pNext; void* handler; int state; };

#pragma optimize("s", on)
// FUNCTION: 0x008ECDFB
void __cdecl __FrameUnwindToState(EHRegistrationNode* pRN, void* pDC, const FuncInfo* pFuncInfo, int targetState)
{
    int curState;
    if (pFuncInfo->maxState <= 128)
        curState = (signed char)pRN->state;
    else
        curState = pRN->state;
    _getptd()->_ProcessingThrow++;
    __try {
        while (curState != targetState) {
            if (curState <= -1 || curState >= pFuncInfo->maxState)
                _inconsistency();
            int next = pFuncInfo->pUnwindMap[curState].toState;
            __try {
                if (pFuncInfo->pUnwindMap[curState].action) {
                    pRN->state = next;
                    _CallSettingFrame(pFuncInfo->pUnwindMap[curState].action, pRN, 0x103);
                }
            } __except (__FrameUnwindFilter((EXCEPTION_POINTERS*)_exception_info())) {
            }
            curState = next;
        }
    } __finally {
        if (_getptd()->_ProcessingThrow > 0)
            _getptd()->_ProcessingThrow--;
    }
    if (curState != targetState)
        _inconsistency();
    pRN->state = curState;
}

// The original translation unit of the object 0x00413660..0x00413870 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AppPCH.h"
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>
#include "ECMemory/PoolScope.h"
#include "Eclipse/IPlatform.h"
#include "ECBase/ECString.h"

Eclipse::IPlatform *g_platform;

// FUNCTION: 0x00413660
void *__cdecl operator new(size_t size)
{
    return ECMemory::Allocate(size, -1);
}

// The exe folds operator new[] with operator new (0x00413660).
void *__cdecl operator new[](size_t size)
{
    return ECMemory::Allocate(size, -1);
}

// The source's out-of-line entries into the pool-ID stack (the address library names them like the callees).
// FUNCTION: 0x00413670 PoolIdTop
unsigned int __cdecl PoolIdTop()
{
    return ECMemory::GetCurrentPoolId();
}

// FUNCTION: 0x00413680 PoolIdPush
void __cdecl PoolIdPush(unsigned int id)
{
    ECMemory::PushPoolId(id);
}

// FUNCTION: 0x00413690 PoolIdPop
void __cdecl PoolIdPop(unsigned int id)
{
    ECMemory::PopPoolId(id);
}

// FUNCTION: 0x004136A0
void *__cdecl ECMemory::ReallocateOrAllocate(void *ptr, unsigned int size)
{
    if (ptr == 0)
    {
        return ::operator new(size);
    }
    return Reallocate(ptr, size);
}

// FUNCTION: 0x004136C0
void __cdecl operator delete(void *memory) throw()
{
    ECMemory::Free(memory);
}

// The exe folds operator delete[] with operator delete (0x004136C0).
void __cdecl operator delete[](void *memory) throw()
{
    ECMemory::Free(memory);
}

// From src/Core/0x0053DEF0_RandomUnitFloat.cpp
// Candidate for 0x0053DEF0 RandomUnitFloat. Check: python tools/daocheck.py
// <this file>

extern unsigned int g_randomState;

// From src/Core/0x007CD860_GetDoubleAtOffset.cpp
// Candidate for 0x007CD860 GetDoubleAtOffset. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

// From src/Core/0x0070A9B0_Rect_ContainsPointWithMargin.cpp

// From src/Core/0x004136D0_ECMemory_AllocateSwapped.cpp
// FUNCTION: 0x004136D0
void *__cdecl ECMemory::AllocateSwapped(int poolId, unsigned int size)
{
    void *p = ECMemory::Allocate(size, poolId);
    return p;
}

namespace ECMemory
{
// The pool scope's inline destructor; the exe calls it out of line only from AllocateInPool's unwind funclet.
// FUNCTION: 0x004136F0 ECMemory::PoolScope::~PoolScope
__forceinline PoolScope::~PoolScope()
{
    ::PoolIdPop(poolId);
}

} // namespace ECMemory

// FUNCTION: 0x00413700
void *__cdecl ECMemory::AllocateInPool(unsigned int size, int poolId, const wchar_t *file, int line)
{
    PoolScope scope(poolId);
    return ECMemory::Allocate(size, -1);
}

// FUNCTION: 0x00413770
int __cdecl GetMaxInt()
{
    return 0x7FFFFFFF;
}

// From src/App/0x00413780_Eclipse_IPlatform_IPlatform.cpp
// FUNCTION: 0x00413780
Eclipse::IPlatform::IPlatform()
{
    g_platform = this;
}

// From src/App/0x00413790_Eclipse_IPlatform_IPlatform.cpp
// FUNCTION: 0x00413790
Eclipse::IPlatform::~IPlatform()
{
    if (g_platform == this)
    {
        g_platform = 0;
    }
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void *Eclipse::IPlatform::vf10()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::CreateMainWindow()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::DestroyMainWindow()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::IsSSESupported()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::IsWindowActive()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Eclipse::IPlatform::PumpSplashScreenMessages()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool Eclipse::IPlatform::SetPendingDisplayMode(int, int, bool)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void Eclipse::IPlatform::SetCursorClientPosition(int, int)
{
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Eclipse::IPlatform::GetCursorEdge(int *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Eclipse::IPlatform::PumpMessages(int *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnEmptyWString (0x00403260)
ECBase::ECString Eclipse::IPlatform::GetExecutableVersion()
{
    return ECBase::ECString();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Eclipse::IPlatform::SetCursorByName(ECBase::ECString *)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Eclipse::IPlatform::ApplyPendingDisplayMode()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Eclipse::IPlatform::ClipCursorToWindow()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Eclipse::IPlatform::CreateSplashScreen()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Eclipse::IPlatform::DestroySplashScreen()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Eclipse::IPlatform::HoldCursor()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Eclipse::IPlatform::ReleaseCursor()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Eclipse::IPlatform::SetForegroundWindow()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Eclipse::IPlatform::ShowMainWindow()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Eclipse::IPlatform::UnclipCursor()
{
}

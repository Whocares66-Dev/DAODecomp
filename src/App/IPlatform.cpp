// The original translation unit of the object 0x00413310..0x00413870 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Eclipse/UpdateTask.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Multithreading/ThreadManager.h"
#include "EclipseGame.h"
#include "Graphics/ISceneInstance.h"
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>
#include "ScriptVariableNames.h"
#include "ClampedUnitFloat.h"
#include "Rect.h"
#include <stdlib.h>
#include <windows.h>
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"

extern ECPrivate::MemoryManager *g_memoryManager;

extern int g_ecMemoryInitialized;

namespace ECMemory
{
extern bool s_poolFallbackEnabled;

}

namespace
{
struct PoolTls
{
    unsigned int ids[32];
    unsigned int count;
};

extern __declspec(thread) PoolTls g_poolTls;

} // namespace

#include "ECMemory/PoolScope.h"
#include "IntLimits.h"

namespace ECMemory
{
void PopPoolId(unsigned int id);

}

extern ECPrivate::MemoryManager *g_memoryManager;

namespace ECMemory
{
extern bool s_poolFallbackEnabled;

}

namespace
{
class PoolIdGuard
{
  public:
    explicit PoolIdGuard(unsigned int id) : poolId(id)
    {
        ECMemory::PushPoolId(id);
    }
    ~PoolIdGuard()
    {
        ECMemory::PopPoolId(poolId);
    }

  private:
    unsigned int poolId;
};

} // namespace

#include "Eclipse/IPlatform.h"

Eclipse::IPlatform *g_platform;

#include <xlocale>
#include "ECBase/ECString.h"
#include <stdarg.h>
#include <stdio.h>
#include <sstream>
#include <vector>
#pragma intrinsic(wcslen)

// From src/App/0x00413310_Eclipse_UpdateTask_Execute.cpp
// FUNCTION: 0x00413310
int Eclipse::UpdateTask::Execute(float step)
{
    if (reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->IsShuttingDown())
    {
        return 4;
    }
    int result;
    if (this->flag18 == 1)
    {
        result = 4;
        delete this;
    }
    else
    {
        result = 2;
        bool updated = EclipseGame::Get()->Update();
        this->flag18 = updated ? 0 : 1;
    }
    return result;
}

// From src/App/0x0040AFE0_EclipseGame_CreateScenes.cpp
// Candidate for 0x0040AFE0 EclipseGame::CreateScenes. Check: python
// tools/daocheck.py <this file>

extern Eclipse::IGraphicsInternal *g_graphics;

// FUNCTION: 0x00413660
void *__cdecl operator new(size_t size)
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

// From src/Core/0x004C0350_WideEqualNoCase.cpp
// Candidate for 0x004C0350 WideEqualNoCase.

// From src/Core/0x004CA9A0_Crc32Wide.cpp
extern const unsigned int g_crc32Table[256];

const unsigned int g_crc32Table[256] = {
    0,          0x77073096, 0xee0e612c, 0x990951ba, 0x76dc419,  0x706af48f, 0xe963a535, 0x9e6495a3, 0xedb8832,
    0x79dcb8a4, 0xe0d5e91e, 0x97d2d988, 0x9b64c2b,  0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
    0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7, 0x136c9856, 0x646ba8c0, 0xfd62f97a,
    0x8a65c9ec, 0x14015c4f, 0x63066cd9, 0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
    0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c, 0xdbbbc9d6, 0xacbcf940, 0x32d86ce3,
    0x45df5c75, 0xdcd60dcf, 0xabd13d59, 0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
    0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924, 0x2f6f7c87, 0x58684c11, 0xc1611dab,
    0xb6662d3d, 0x76dc4190, 0x1db7106,  0x98d220bc, 0xefd5102a, 0x71b18589, 0x6b6b51f,  0x9fbfe4a5, 0xe8b8d433,
    0x7807c9a2, 0xf00f934,  0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x86d3d2d,  0x91646c97, 0xe6635c01, 0x6b6b51f4,
    0x1c6c6162, 0x856530d8, 0xf262004e, 0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
    0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65, 0x4db26158, 0x3ab551ce, 0xa3bc0074,
    0xd4bb30e2, 0x4adfa541, 0x3dd895d7, 0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
    0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa, 0xbe0b1010, 0xc90c2086, 0x5768b525,
    0x206f85b3, 0xb966d409, 0xce61e49f, 0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
    0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x3b6e20c,  0x74b1d29a, 0xead54739, 0x9dd277af, 0x4db2615,
    0x73dc1683, 0xe3630b12, 0x94643b84, 0xd6d6a3e,  0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0xa00ae27,  0x7d079eb1,
    0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb, 0x196c3671, 0x6e6b06e7, 0xfed41b76,
    0x89d32be0, 0x10da7a5a, 0x67dd4acc, 0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
    0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b, 0xd80d2bda, 0xaf0a1b4c, 0x36034af6,
    0x41047a60, 0xdf60efc3, 0xa867df55, 0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
    0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28, 0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7,
    0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d, 0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x26d930a,  0x9c0906a9, 0xeb0e363f,
    0x72076785, 0x5005713,  0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0xcb61b38,  0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7,
    0xbdbdf21,  0x86d3d2d4, 0xf1d4e242, 0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
    0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69, 0x616bffd3, 0x166ccf45, 0xa00ae278,
    0xd70dd2ee, 0x4e048354, 0x3903b3c2, 0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
    0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9, 0xbdbdf21c, 0xcabac28a, 0x53b39330,
    0x24b4a3a6, 0xbad03605, 0xcdd70693, 0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
    0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d};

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

// From src/Core/0x004136F0_ECMemory_PoolScope_PoolScope.cpp
// FUNCTION: 0x004136F0
inline __declspec(noinline) ECMemory::PoolScope::~PoolScope()
{
    ECMemory::PopPoolId(this->poolId);
}

// VC8 keeps the allocation result in the original register when the pool stack
// helpers are in a separate unit.
// FUNCTION: 0x00413700
void *__cdecl ECMemory::AllocateInPool(unsigned int size, int poolId, const wchar_t *file, int line)
{
    PoolIdGuard scope(poolId);
    return ECMemory::Allocate(size, -1);
}

void dao_emit_PoolScope_dtor(ECMemory::PoolScope *p)
{
    p->~PoolScope();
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

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void *Eclipse::IPlatform::vf10()
{
    return 0;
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

#include "Multithreading/ScopedLock.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "Renderer/MoviePlayerInternal.h"

extern "C" __declspec(dllimport) void __stdcall BinkClose(void* bink);

// The Bink handle's frame count and rate (Bink's own structure; no header declares it)
struct BinkInfo {
    char pad0[8];
    int frames;          // +0x8
    char pad1[8];
    int frameRate;       // +0x14
    int frameRateDiv;    // +0x18
};

// FUNCTION: 0x00468BF0
float Renderer::MoviePlayerInternal::GetDuration(const ECBase::ECString& name)
{
    float result = -1.0f;
    Multithreading::ScopedLock lock(&mutex, true);
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(name);
    void* bink = OpenBink(path, 0x400);
    if (bink != 0) {
        BinkInfo* info = (BinkInfo*)bink;
        result = (float)(unsigned int)info->frames / ((float)(unsigned int)info->frameRate / (float)(unsigned int)info->frameRateDiv);
        BinkClose(bink);
    }
    return result;
}

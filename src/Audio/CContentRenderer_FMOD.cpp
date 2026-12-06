// The original translation unit of the object 0x005BE210..0x005BE410 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AudioPCH.h"
#ifndef WIN32
#define WIN32
#endif
#include <windows.h>
#include <fmod.hpp>
#include <fmod_event.hpp>
#include <xmmintrin.h>
#include <math.h>
#include <stdlib.h>
#include <new>
#include <vector>

#include "EclipsePrivate/CContentRenderer.h"
#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "EclipsePrivate/ReverbChannelGroup.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/FileAccess.h"
#include "ECMemory/Pools.h"
#include "FMODFileHandle.h"
#include "Resources.h"

extern const unsigned char DAT_00AF0460;

// From src/Audio/0x005BE2D0_FMODFileReadCallback.cpp
extern "C" void *memcpy(void *dst, const void *src, unsigned int count);

inline Resources::~Resources()
{
    Release();
}

namespace EclipsePrivate
{
// FUNCTION: 0x005BE1C0
ECBase::ECString ReverbChannelGroup::GetName()
{
    return name;
}

} // namespace EclipsePrivate

// FUNCTION: 0x005BE1E0
void *F_CALLBACK FMODMemoryReallocCallback(void *ptr, unsigned int size, FMOD_MEMORY_TYPE type)
{
    return ECMemory::ReallocateOrAllocate(ptr, size);
}

// FUNCTION: 0x005BE200
void F_CALLBACK FMODMemoryFreeCallback(void *ptr, FMOD_MEMORY_TYPE type)
{
    ::operator delete(ptr);
}

// FUNCTION: 0x005BE210
FMODFileHandle::FMODFileHandle() : sem10(1, 1)
{
}

// FUNCTION: 0x005BE270
FMODFileHandle::~FMODFileHandle()
{
}

// FUNCTION: 0x005BE2D0
FMOD_RESULT F_CALLBACK FMODFileReadCallback(void *handle, void *buf, unsigned int count, unsigned int *read,
                                            void *userdata)
{
    FMODFileHandle *s = static_cast<FMODFileHandle *>(handle);
    if (s == 0)
        return FMOD_ERR_INVALID_PARAM;
    if (read != 0)
    {
        s->sem10.Wait(0xffffffff);
        unsigned int avail;
        if (s->pos < s->size0C)
            avail = s->size0C - s->pos;
        else
            avail = 0;
        if (s->file != 0)
        {
            unsigned int n = avail;
            if (count <= avail)
                n = count;
            *read = s->file->Read(buf, n, 1);
        }
        else
        {
            unsigned int n = count;
            if (count > avail)
                n = avail;
            *read = n;
            if (avail == 0)
            {
                s->sem10.Release(1);
                return FMOD_ERR_FILE_EOF;
            }
            memcpy(buf, (char *)s->resource.Data() + s->pos, n);
        }
        s->pos += *read;
        if (*read < count)
        {
            s->sem10.Release(1);
            return FMOD_ERR_FILE_EOF;
        }
        s->sem10.Release(1);
    }
    return FMOD_OK;
}

// FUNCTION: 0x005BE390
FMOD_RESULT F_CALLBACK FMODFileSeekCallback(void *handle, unsigned int pos, void *userdata)
{
    FMODFileHandle *h = (FMODFileHandle *)handle;
    if (h == 0)
    {
        return FMOD_ERR_INVALID_PARAM;
    }
    h->sem10.Wait(0xffffffff);
    if (h->file != 0)
    {
        unsigned long r = h->file->Seek(DAT_00AF0460, pos, 0);
        if (r >= (unsigned long)h->size0C)
        {
            h->sem10.Release(1);
            return FMOD_ERR_FILE_EOF;
        }
    }
    else
    {
        if (pos >= h->size0C)
        {
            h->sem10.Release(1);
            return FMOD_ERR_FILE_EOF;
        }
    }
    h->pos = pos;
    h->sem10.Release(1);
    return FMOD_OK;
}

#pragma inline_depth(0)
#pragma inline_depth()

bool EclipsePrivate::CContentRenderer::Init(Settings *, bool, void *)
{
    return false;
}

unsigned long EclipsePrivate::CContentRenderer_FMOD::s_initThreadId;

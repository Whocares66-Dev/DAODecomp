#include "EclipsePrivate/CContentRenderer.h"
#include <windows.h>
#include <string.h>
#include <fmod.hpp>
#include <fmod_event.hpp>
#include "ECBase/ECString.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "Settings.h"

// From
// src/Audio/0x005BDCE0_EclipsePrivate_CContentRenderer_CContentRenderer.cpp
// FUNCTION: 0x005BDCE0
EclipsePrivate::CContentRenderer::~CContentRenderer()
{
}

// From
// src/Audio/0x005BDD00_EclipsePrivate_CContentRenderer_SetListenerPosition.cpp
// FUNCTION: 0x005BDD00
void EclipsePrivate::CContentRenderer::SetListenerPosition(const float *position)
{
    __m128 v = _mm_load_ps(position);
    _mm_store_ps((float *)&this->listenerPosition, v);
}

// From
// src/Audio/0x005BDD20_EclipsePrivate_CContentRenderer_SetListenerOrientation.cpp
// FUNCTION: 0x005BDD20
void EclipsePrivate::CContentRenderer::SetListenerOrientation(const float *forward, const float *up)
{
    *(__m128 *)&this->listenerUp = *(const __m128 *)up;
    *(__m128 *)&this->listenerForward = *(const __m128 *)forward;
}

// From src/Audio/0x005C54B0_EclipsePrivate_CContentRenderer_FMOD_Init.cpp
#ifndef WIN32
#define WIN32
#endif
void *F_CALLBACK FMODMemoryAllocCallback(unsigned int size, FMOD_MEMORY_TYPE type);
void *F_CALLBACK FMODMemoryReallocCallback(void *ptr, unsigned int size, FMOD_MEMORY_TYPE type);
void F_CALLBACK FMODMemoryFreeCallback(void *ptr, FMOD_MEMORY_TYPE type);
FMOD_RESULT F_CALLBACK FMODFileOpenCallback(const char *name, int unicode, unsigned int *filesize, void **handle,
                                            void **userdata);
FMOD_RESULT F_CALLBACK FMODFileCloseCallback(void *handle, void *userdata);
FMOD_RESULT F_CALLBACK FMODFileReadCallback(void *handle, void *buffer, unsigned int sizebytes, unsigned int *bytesread,
                                            void *userdata);
FMOD_RESULT F_CALLBACK FMODFileSeekCallback(void *handle, unsigned int pos, void *userdata);
extern FMOD::EventSystem *g_fmodEventSystem;
FMOD::System *g_fmodSystem;
extern unsigned char g_fmodUp;
namespace EclipsePrivate
{
class ReverbChannelGroup;
}
EclipsePrivate::ReverbChannelGroup *__cdecl CreateReverbChannelGroup(const ECBase::ECString &, int,
                                                                     EclipsePrivate::ReverbChannelGroup *, bool);
bool IsLogSuppressed();
#define LOG(line, message)                                                                                             \
    if (!IsLogSuppressed() && EngineServices::Get())                                                                   \
    ECLog::Log((ECLog *)EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", line, 0x15, message)

// The exe shares this with other identical functions (0x00738C90).
void EclipsePrivate::CContentRenderer::vf20(int, int)
{
}

// The original translation unit of the object 0x005BDCE0..0x005BDFD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AudioPCH.h"
#ifndef WIN32
#define WIN32
#endif
#include <limits>
#include <fmod.hpp>
#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "EclipsePrivate/CContent.h"
namespace FMOD { class Event; }

// File-scope math constant in .rdata (0x00AFF07C) preceding CContentRenderer::vftable.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kCContentEpsilon = 0.000001f; // 0x00AFF07C

static float DAT_00c324fc = std::numeric_limits<float>::infinity();

static double DAT_00c32500 = std::numeric_limits<double>::infinity();

FMOD::System *g_fmodSystem;

// FUNCTION: 0x005BDCE0
EclipsePrivate::CContentRenderer::~CContentRenderer()
{
}

// FUNCTION: 0x005BDD00
void EclipsePrivate::CContentRenderer::SetListenerPosition(const float *position)
{
    __m128 v = _mm_load_ps(position);
    _mm_store_ps((float *)&this->listenerPosition, v);
}

// FUNCTION: 0x005BDD20
void EclipsePrivate::CContentRenderer::SetListenerOrientation(const float *forward, const float *up)
{
    *(__m128 *)&this->listenerUp = *(const __m128 *)up;
    *(__m128 *)&this->listenerForward = *(const __m128 *)forward;
}

// The exe shares this with other identical functions (0x00738C90).
void EclipsePrivate::CContentRenderer::vf20(int, int)
{
}

// FUNCTION: 0x005BDD40
EclipsePrivate::CContentRenderer *EclipsePrivate::CreateContentRenderer_FMOD()
{
    return new CContentRenderer_FMOD();
}

// From src/Audio/0x005BDDB0_EclipsePrivate_CContent_CContent.cpp
// FUNCTION: 0x005BDDB0
EclipsePrivate::CContent::CContent()
{
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    orientation.x = 0.0f;
    orientation.y = 0.0f;
    orientation.z = 0.0f;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    panLevel = 0.0f;
    directOcclusion = 0.0f;
    reverbOcclusion = 0.0f;
    Math::Vector4f tmp;
    tmp.x = 0.0f;
    tmp.y = -1.0f;
    tmp.z = 0.0f;
    orientation.v = tmp.v;
}

// From src/Audio/0x005BDE20_EclipsePrivate_CContent_LoadEvent.cpp
// FUNCTION: 0x005BDE20
bool EclipsePrivate::CContent::LoadEvent(const ECBase::ECString *name, bool flag, unsigned char wantsCallback)
{
    eventPath = *name;
    return false;
}

// From src/Audio/0x005BDE40_EclipsePrivate_CContent_GetOcclusion.cpp
// FUNCTION: 0x005BDE40
void EclipsePrivate::CContent::GetOcclusion(float *direct, float *reverb)
{
    *direct = this->directOcclusion;
    *reverb = this->reverbOcclusion;
}

// FUNCTION: 0x005BDE60
void EclipsePrivate::CContent::SetOcclusion(float directOcclusion, float reverbOcclusion)
{
    this->directOcclusion = directOcclusion;
    this->reverbOcclusion = reverbOcclusion;
}

// From src/Audio/0x005BDE80_EclipsePrivate_CContent_GetPanLevel.cpp
// FUNCTION: 0x005BDE80
void EclipsePrivate::CContent::GetPanLevel(float *panLevel)
{
    *panLevel = this->panLevel;
}

// From src/Audio/0x005BDE90_EclipsePrivate_CContent_Set3DPanLevel.cpp
// FUNCTION: 0x005BDE90
void EclipsePrivate::CContent::Set3DPanLevel(float panLevel)
{
    this->panLevel = panLevel;
}

// From src/Audio/0x005BDEA0_EclipsePrivate_CContent_Set3DVelocity.cpp
// FUNCTION: 0x005BDEA0
void EclipsePrivate::CContent::Set3DVelocity(const float *v)
{
    velocity.v = _mm_load_ps(v);
}

// From src/Audio/0x005BDEC0_EclipsePrivate_CContent_Set3DPosition.cpp
// FUNCTION: 0x005BDEC0
void EclipsePrivate::CContent::Set3DPosition(const float *pos)
{
    position.v = *(const __m128 *)pos;
}

// Folded with IRoomLayout::SetFogColor, 0x005CE3A0 (a 16-byte copy into the member at +0x50); the
// annotation is on that one.
void EclipsePrivate::CContent::Set3DOrientation(const float *forward)
{
    orientation.v = *(const __m128 *)forward;
}

// From src/Audio/0x005BDEE0_EclipsePrivate_CContent_CContent.cpp
// FUNCTION: 0x005BDEE0
EclipsePrivate::CContent::~CContent()
{
}

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool EclipsePrivate::CContent::vf3C(int, int, int)
{
    return 0;
}

// the exe folds this trivial body with bytes 83c8ffc20400 (0x00401E40)
int EclipsePrivate::CContent::GetParameterIndex(ECBase::ECString *)
{
    return -1;
}

// the exe folds this trivial body with bytes 33c0c3cccccc (0x004137B0)
FMOD::Event * EclipsePrivate::CContent::GetEvent()
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20c00cc (0x004137D0)
bool EclipsePrivate::CContent::GetInfo(float *, int *, int *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20c00cc (0x004137D0)
bool EclipsePrivate::CContent::SetParameter(ECBase::ECString *, float, bool)
{
    return 0;
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void EclipsePrivate::CContent::SetPitchOffset(float)
{
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void EclipsePrivate::CContent::SetReverbPresetName(ECBase::ECString const &)
{
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void EclipsePrivate::CContent::SetVolume(float)
{
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool EclipsePrivate::CContent::ApplyReverbInstance()
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool EclipsePrivate::CContent::ApplyVolumeAndPitch()
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool EclipsePrivate::CContent::EnsureEventLoaded()
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool EclipsePrivate::CContent::FreeEvent()
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool EclipsePrivate::CContent::IsReady()
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool EclipsePrivate::CContent::IsValid()
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool EclipsePrivate::CContent::Pause()
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool EclipsePrivate::CContent::Resume()
{
    return 0;
}

// the exe folds this trivial body with bytes c20800cccccc (0x00738C90)
void EclipsePrivate::CContent::GetSoundDefIndex(int *, ECBase::ECString &)
{
}

// the exe folds this trivial body with bytes c20800cccccc (0x00738C90)
void EclipsePrivate::CContent::SetSoundDefIndex(int, ECBase::ECString const &)
{
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool EclipsePrivate::CContent::GetGroupName(ECBase::ECString *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool EclipsePrivate::CContent::GetPlaybackPositionMs(unsigned __int64 *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool EclipsePrivate::CContent::GetPositionMs(unsigned int *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool EclipsePrivate::CContent::IsAmbientVO(ECBase::ECString *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool EclipsePrivate::CContent::IsPlaying(bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool EclipsePrivate::CContent::Play(bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool EclipsePrivate::CContent::SetCustomRolloffMaxDistance(float)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool EclipsePrivate::CContent::SetEventProperties(EventProperties const *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool EclipsePrivate::CContent::Stop(bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CContent::GetEventProperties(EventProperties *, bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CContent::GetLengthMs(unsigned __int64 *, bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CContent::GetParameterInfoByIndex(int, EclipsePrivate::ParamInfo *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CContent::GetProperty(ECBase::ECString *, void *)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EclipsePrivate::CContent::GetCategoryName(ECBase::ECString &) const
{
}

// the exe folds this trivial body with Stub::ReturnZeroFloat (0x0083A430)
float EclipsePrivate::CContent::GetPitchOffset()
{
    return 0.0f;
}

// the exe folds this trivial body with Stub::ReturnZeroFloat (0x0083A430)
float EclipsePrivate::CContent::GetVolume()
{
    return 0.0f;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CContent::SetPlaybackPositionMs(unsigned long long)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CContent::SetParameterByIndex(int, void const *)
{
    return 0;
}

bool EclipsePrivate::CContentRenderer::Init(Settings *, bool, void *)
{
    return false;
}

// FUNCTION: 0x00ACFF40 `dynamic initializer for 'DAT_00c324fc''
// FUNCTION: 0x00ACFF50 `dynamic initializer for 'DAT_00c32500''

#include "BINK.h"
#include "BinkVideo.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "Renderer/MoviePlayerInternal.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"
#include <windows.h>

namespace Graphics
{
GraphicsDriver *GetDirectDriver();
GraphicsDriver *GetCurrentDriver();
} // namespace Graphics

namespace BinkVideo
{
void ReleaseDrawResources(Graphics::GraphicsDriver *driver);
} // namespace BinkVideo

extern "C" __declspec(dllimport) BINK *__stdcall BinkOpen(const char *name, unsigned flags);
extern "C" __declspec(dllimport) void __stdcall BinkClose(BINK *bink);
extern "C" __declspec(dllimport) void *__stdcall BinkOpenDirectSound(unsigned int param);
extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void *open, void *param);
extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(BINK *bink, int track, int volume);
extern "C" __declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(BINK *bink, BINKFRAMEBUFFERS *info);
extern "C" __declspec(dllimport) void __stdcall BinkRegisterFrameBuffers(BINK *bink, BINKFRAMEBUFFERS *buffers);
extern "C" __declspec(dllimport) void __stdcall BinkGetSummary(BINK *bink, void *summary);
extern "C" __declspec(dllimport) unsigned __stdcall BinkGetKeyFrame(BINK *bink, unsigned frame, int flags);
extern "C" __declspec(dllimport) int __stdcall BinkGoto(BINK *bink, unsigned frame, int flags);
extern "C" __declspec(dllimport) void __stdcall BinkPause(BINK *bink, int pause);
extern "C" __declspec(dllimport) int __stdcall BinkWait(BINK *bink);
extern "C" __declspec(dllimport) void __stdcall BinkDoFrame(BINK *bink);
extern "C" __declspec(dllimport) int __stdcall BinkShouldSkip(BINK *bink);
extern "C" __declspec(dllimport) void __stdcall BinkNextFrame(BINK *bink);

// FUNCTION: 0x00510400
void Renderer::MoviePlayerInternal::SetVolume(int volume)
{
    this->volume = volume;
}

typedef StringMap<unsigned int, ECBase::ECString>::Map PreloadedMap;

// ClearPreloaded's hash_map::clear keeps the list's clear and the bucket
// vector's assign inline (erase and _Insert_n stay out of line).
template <> __forceinline void std::list<PreloadedMap::value_type>::clear()
{
    _Nodeptr _Pnext;
    _Nodeptr _Pnode = _Nextnode(_Myhead);
    _Nextnode(_Myhead) = _Myhead;
    _Prevnode(_Myhead) = _Myhead;
    _Mysize = 0;
    for (; _Pnode != _Myhead; _Pnode = _Pnext)
    {
        _Pnext = _Nextnode(_Pnode);
        this->_Alnod.destroy(_Pnode);
        this->_Alnod.deallocate(_Pnode, 1);
    }
}

template <>
__forceinline void std::vector<PreloadedMap::_Myvec_value_type>::_Assign_n(size_type _Count,
                                                                           const PreloadedMap::_Myvec_value_type &_Val)
{
    PreloadedMap::_Myvec_value_type _Tmp = _Val;
    erase(begin(), end());
    insert(begin(), _Count, _Tmp);
}

template <>
__forceinline void std::vector<PreloadedMap::_Myvec_value_type>::assign(size_type _Count,
                                                                        const PreloadedMap::_Myvec_value_type &_Val)
{
    _Assign_n(_Count, _Val);
}

template <> __forceinline void PreloadedMap::_Mybase::clear()
{
    _List.clear();
    _Vec.assign(min_buckets + 1, end());
    _Mask = 1;
    _Maxidx = 1;
}

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}
} // namespace ECBase

template <> unsigned int &PreloadedMap::operator[](const ECBase::ECString &);
template <> PreloadedMap::size_type PreloadedMap::erase(const ECBase::ECString &);

static __forceinline float PixelExtent(int pixels)
{
    return static_cast<float>(static_cast<unsigned>(pixels));
}

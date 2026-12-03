#include "D3DDeviceInfo.h"
#include "D3DDeviceCombo.h"

template __declspec(noinline) __declspec(nothrow) void std::vector<D3DDeviceCombo *>::_Tidy();
template __declspec(noinline) __declspec(nothrow) void std::vector<D3DFORMAT>::_Tidy();
template __declspec(noinline) __declspec(nothrow) void std::vector<D3DMULTISAMPLE_TYPE>::_Tidy();
template __declspec(noinline) __declspec(nothrow) void std::vector<DWORD>::_Tidy();
template __declspec(noinline) __declspec(nothrow) void std::vector<UINT>::_Tidy();
template __declspec(noinline) __declspec(nothrow) void std::vector<D3DDSMSConflict>::_Tidy();

template <> __forceinline std::vector<D3DDeviceCombo *>::~vector()
{
    _Tidy();
}
template <> __forceinline std::vector<D3DFORMAT>::~vector()
{
    _Tidy();
}
template <> __forceinline std::vector<D3DMULTISAMPLE_TYPE>::~vector()
{
    _Tidy();
}
template <> __forceinline std::vector<DWORD>::~vector()
{
    _Tidy();
}
template <> __forceinline std::vector<UINT>::~vector()
{
    _Tidy();
}
template <> __forceinline std::vector<D3DDSMSConflict>::~vector()
{
    _Tidy();
}

template <> __forceinline ECBase::ECDynArray<D3DDeviceCombo *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<D3DFORMAT>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<D3DMULTISAMPLE_TYPE>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<DWORD>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<UINT>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<D3DDSMSConflict>::~ECDynArray()
{
}

// FUNCTION: 0x0086D560
D3DDeviceInfo::~D3DDeviceInfo()
{
    unsigned int count = combos.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        D3DDeviceCombo *p = *combos.GetOrDefault(i);
        delete p;
    }
    combos.Clear(false);
}

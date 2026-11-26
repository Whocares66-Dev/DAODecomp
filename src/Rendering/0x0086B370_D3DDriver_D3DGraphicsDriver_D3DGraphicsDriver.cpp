#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"
#include "D3DDriver/D3DResetable.h"

namespace D3DDriver {
void __cdecl ClearScratchTextureCache();
}

namespace std {
template<> inline __declspec(noinline) void vector<D3DDriver::D3DResetable*>::_Tidy()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}
template<> inline __declspec(noinline) void vector<D3DDriver::D3DStateChange>::_Tidy()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}
}

inline D3DDriver::D3DStateCache::~D3DStateCache() {}

// FUNCTION: 0x0086B370
D3DDriver::D3DGraphicsDriver::~D3DGraphicsDriver()
{
    if (capsDriver != 0) {
        delete capsDriver;
    }
    delete parameterCopy;
    ClearScratchTextureCache();
    unsigned int count = resetables.size();
    for (unsigned int i = 0; i < count; ++i) {
        resetables[i]->OnDeviceLost((int)device);
        resetables[i]->registered = false;
    }
    if (device != 0) {
        while (device->Release() != 0) {
        }
    }
}

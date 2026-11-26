#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

template<> inline __declspec(noinline) void std::vector<void*>::_Tidy() throw()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

template<> inline __declspec(noinline) void std::vector<GraphicsStructures::EmitterPhysicsBindRule>::_Tidy()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

// FUNCTION: 0x00561980
GraphicsStructures::ObjectNodeEmitterBlueprint::~ObjectNodeEmitterBlueprint()
{
    if (spawnVolume)
        delete spawnVolume;
}

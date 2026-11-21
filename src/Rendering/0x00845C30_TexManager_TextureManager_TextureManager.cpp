#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Multithreading {

class SynchSafePointer {
public:
    int pad0[7];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace Stub {
void Destroy_Map_WString_0xC_Handle_0x28();
class MapWString {
public:
    int pad0[0x30 / 4];
    ~MapWString();
};
}

namespace std {
class wstring {
public:
    int pad0[7];
    ~wstring();
};
template<class T> class vector {
public:
    int pad0[5];
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace TexManager {
class TextureManager : public Graphics::IMemoryFootprint {
public:
    virtual ~TextureManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    Stub::MapWString map04;
    Stub::MapWString map34;
    std::vector<Multithreading::SynchSafePointer> vec64;
    std::wstring str78;
    Multithreading::SynchSafePointer ssp94;
    Multithreading::Mutex mutexB0;
    void Shutdown();
};
}

// FUNCTION: 0x00845C30
TexManager::TextureManager::~TextureManager()
{
    Shutdown();
}

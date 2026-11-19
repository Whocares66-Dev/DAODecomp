#include <windows.h>

namespace stdext {
template<class T> class _Hash {
public:
    ~_Hash();
    int pad[0x44 / 4];
};
}

namespace std {
template<class T> class vector {
public:
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
template<> class vector<void*> {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[4];
};
}

namespace Multithreading {
class Mutex {
public:
    ~Mutex();
    int pad[10];
};
}

namespace Renderer {
class LightStatePool {
public:
    ~LightStatePool();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager : public Graphics::IMemoryFootprint {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
    stdext::_Hash<int> hash;
    std::vector<int> vec48;
    std::vector<int> vec58;
    std::vector<int> vec68;
    std::vector<void*> vec78;
    Multithreading::Mutex mutex88;
    Renderer::LightStatePool lightStatePoolB0;
};
}

// FUNCTION: 0x00579710
GraphicsStructures::GraphicsStructuresManager::~GraphicsStructuresManager()
{
}

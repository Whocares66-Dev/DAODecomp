#include <windows.h>

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    void VectorReserveIfLarger(unsigned int n);
    int pad[4];
};
}

namespace Umbra {
class Commander {
public:
    Commander();
    virtual ~Commander();
    int unk4;
};
}

namespace Renderer {
class EclipseUmbraCommander : public Umbra::Commander {
public:
    EclipseUmbraCommander(void* owner);
    virtual ~EclipseUmbraCommander();
    virtual void command(unsigned int command);
    void* owner;
    unsigned char flag;
    std::vector<unsigned int> v1;
    std::vector<unsigned int> v2;
    std::vector<unsigned int> v3;
};
}

// FUNCTION: 0x0045C6C0
Renderer::EclipseUmbraCommander::EclipseUmbraCommander(void* owner)
    : Umbra::Commander(), owner(owner), v1(0), v2(0), v3(0)
{
    v1.VectorReserveIfLarger(0x200);
    v3.VectorReserveIfLarger(0x100);
    v2.VectorReserveIfLarger(0x400);
    flag = 0;
}

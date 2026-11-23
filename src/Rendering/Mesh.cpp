#include "../../include/GraphicsStructures/Mesh.h"

namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
template<> vector<unsigned>::vector(size_type);
template<> void vector<unsigned>::_Tidy() throw();
}

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

extern Graphics::IMemoryFootprint* DAT_00c31a98;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Graphics {
void* GetSubmitDriver();
}

namespace Graphics {
class ISubmitDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void ReleaseBuffer(void* b);
};
}

// From src/Rendering/0x005553D0_GraphicsStructures_Mesh_GetMemoryFootprint.cpp
// FUNCTION: 0x005553D0
void GraphicsStructures::Mesh::GetMemoryFootprint(int* firstTotal, int* secondTotal)
{
    int fir, sec;
    *firstTotal = 0;
    *secondTotal = 0;
    *firstTotal += GetVectorByteSize_0x8() + 0xac;
    *firstTotal += name.size() * 2;
    ECBase::ECDynArray<Graphics::IMemoryFootprint*>& buffers = reinterpret_cast<ECBase::ECDynArray<Graphics::IMemoryFootprint*>&>(chunks);
    int n = buffers.Size();
    for (int i = 0; i < n; ++i) {
        buffers[i]->GetMemoryFootprint(&fir, &sec);
        *firstTotal += fir;
        *secondTotal += sec;
    }
    if (deviceBuffer0 != 0) {
        deviceBuffer0->GetMemoryFootprint(&fir, &sec);
        *firstTotal += fir;
        *secondTotal += sec;
    }
    if (deviceBuffer1 != 0) {
        deviceBuffer1->GetMemoryFootprint(&fir, &sec);
        *firstTotal += fir;
        *secondTotal += sec;
    }
}

// From src/Rendering/0x00555590_GraphicsStructures_Mesh_Mesh.cpp
// FUNCTION: 0x00555590
GraphicsStructures::Mesh::~Mesh()
{
    if (ownsDeviceBuffers != 0) {
        if (deviceBuffer0 != 0) {
            ((Graphics::ISubmitDriver*)Graphics::GetSubmitDriver())->ReleaseBuffer(deviceBuffer0);
        }
        if (deviceBuffer1 != 0) {
            ((Graphics::ISubmitDriver*)Graphics::GetSubmitDriver())->ReleaseBuffer(deviceBuffer1);
        }
    }
    ((ECBase::ECDynArray<void*>*)&chunks)->DeleteAll(false);
}

// From src/Rendering/0x005556F0_GraphicsStructures_Mesh_Mesh.cpp
// FUNCTION: 0x005556F0
GraphicsStructures::Mesh::Mesh(int flag)
    : Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>(),
      name(),
      unk24(1),
      ownsDeviceBuffers(flag),
      deviceBuffer0(0),
      deviceBuffer1(0),
      chunks(0),
      field58(0)
{
}


#include <vector>
#include "../../include/Graphics/MaterialLogicBlock.h"

namespace std {
template<> vector<unsigned>::vector(size_type);
template<> void vector<unsigned>::_Tidy() throw();
template<> void vector<unsigned>::push_back(const unsigned&);
}
template<class T> __forceinline ECBase::ECDynArray<T>::ECDynArray(int n) { reinterpret_cast<std::vector<unsigned>*>(this)->std::vector<unsigned>::vector(n); }
template<class T> __forceinline ECBase::ECDynArray<T>::~ECDynArray() { reinterpret_cast<std::vector<unsigned>*>(this)->~vector(); }
template<class T> __forceinline void ECBase::ECDynArray<T>::push_back(const unsigned& value) { reinterpret_cast<std::vector<unsigned>*>(this)->push_back(value); }


inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

extern int g_graphicsDetailLevel;

namespace Graphics {
class Technique {
public:
    virtual void vf00();
    virtual void vf04();
    virtual unsigned char vf08(int mode);
};
}

namespace Graphics {
class GraphicsDevice {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual Technique* vf2A();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

#include <stddef.h>
namespace {
typedef Graphics::MaterialLogicBlock StdLayoutClass0;
typedef char StdOffset0_children[offsetof(StdLayoutClass0, children) == 0x4 ? 1 : -1];
typedef char StdOffset0_technique14[offsetof(StdLayoutClass0, technique14) == 0x14 ? 1 : -1];
typedef char StdOffset0_flag18[offsetof(StdLayoutClass0, flag18) == 0x18 ? 1 : -1];
typedef char StdOffset0_unk1C[offsetof(StdLayoutClass0, unk1C) == 0x1C ? 1 : -1];
}

// From src/Rendering/0x00507260_Graphics_MaterialLogicBlock_SetTechnique.cpp
// FUNCTION: 0x00507260
void Graphics::MaterialLogicBlock::SetTechnique(void* technique)
{
    if (technique14 == 0) {
        technique14 = (MaterialTechnique*)technique;
    }
}

// From src/Rendering/0x00507280_Graphics_MaterialLogicBlock_TestsPass.cpp
// FUNCTION: 0x00507280
unsigned char Graphics::MaterialLogicBlock::TestsPass(void* device)
{
    unsigned char bl = 1;
    Graphics::Technique* t = ((Graphics::GraphicsDevice*)device)->vf2A();
    unsigned char noDetail = g_graphicsDetailLevel == 0;
    if (unk1C & 3) {
        if (unk1C & 2) {
            bl = (bl == noDetail) ? bl : (t->vf08(2) & 1);
        }
        if (unk1C & 1) {
            if (noDetail == 1) {
                return 0;
            }
            bl = bl & t->vf08(3);
        }
        if (bl == 0) {
            goto done;
        }
    }
    if (unk1C & 0x1c) {
        unsigned char r = 0;
        switch (g_graphicsDetailLevel) {
        case 3:
            r = ((unsigned)unk1C >> 2) & 1;
        case 2:
            r |= ((unsigned)unk1C >> 3) & 1;
        case 1:
            r |= ((unsigned)unk1C >> 4) & 1;
        }
        bl &= r;
    }
done:
    return bl;
}

// From src/Rendering/0x00507330_Graphics_MaterialLogicBlock_Validate.cpp
// FUNCTION: 0x00507330
bool Graphics::MaterialLogicBlock::Validate() {
 if (technique14) {
  if (children.size()) flag18 = false;
  if (!((Stub*)technique14)->GetByte_0x20()) flag18 = false;
 }
 if (flag18 && children.first) {
  unsigned i = children.last - children.first;
  while (i) {
   --i;
   if (!children[i]->Validate()) { flag18 = false; break; }
  }
 }
 return flag18;
}

// From src/Rendering/0x005073C0_Graphics_MaterialLogicBlock_SelectTechnique.cpp
// FUNCTION: 0x005073C0
Graphics::MaterialTechnique* Graphics::MaterialLogicBlock::SelectTechnique(void* device)
{
    if (!TestsPass(device)) {
        return 0;
    }
    if (technique14 != 0) {
        bool ok = technique14->ValidatePasses();
        if (ok == 0) {
            flag18 = ok;
            return 0;
        }
        return technique14;
    }
    unsigned int count = children.Size();
    for (unsigned int i = 0; i < count; ++i) {
        MaterialLogicBlock* child = children[i];
        MaterialTechnique* r = child->SelectTechnique(device);
        if (r != 0) {
            return r;
        }
    }
    flag18 = false;
    return 0;
}

// From src/Rendering/0x00507450_Graphics_MaterialLogicBlock_GetMemoryFootprint.cpp
// FUNCTION: 0x00507450
void Graphics::MaterialLogicBlock::GetMemoryFootprint(int* systemBytes, int* otherBytes) {
    int system, other;
    int i = 0;
    *systemBytes = i;
    *otherBytes = i;
    *systemBytes += sizeof(*this);
    int count;
    count = children.Count();
    for (; i < count; ++i) {
        children[i]->GetMemoryFootprint(&system, &other);
        *systemBytes += system;
        *otherBytes += other;
    }
    if (technique14) {
        technique14->GetMemoryFootprint(&system, &other);
        *systemBytes += system;
        *otherBytes += other;
    }
}

// From src/Rendering/0x00507500_Graphics_MaterialLogicBlock_VisitShaders.cpp
// FUNCTION: 0x00507500
void Graphics::MaterialLogicBlock::VisitShaders(void* visitor) {
    if (technique14) technique14->VisitShaders(visitor);
    for (unsigned i = 0; i < children.Size(); ++i) {
        children[i]->VisitShaders(visitor);
    }
}

// From src/Rendering/0x00507570_Graphics_MaterialLogicBlock_MaterialLogicBlock.cpp
// FUNCTION: 0x00507570
Graphics::MaterialLogicBlock::~MaterialLogicBlock() {
    if (technique14) {
        delete technique14;
        technique14 = 0;
    }
    ECBase::ECDynArray<MaterialLogicBlock*>* fp = &children;
    if (fp->first) {
        unsigned i = fp->last - fp->first;
        if (i) do {
            --i;
            delete fp->ForDelete(i);
        } while (i);
    }
}

// From src/Rendering/0x00507650_Graphics_MaterialLogicBlock_MaterialLogicBlock.cpp
// FUNCTION: 0x00507650
Graphics::MaterialLogicBlock::MaterialLogicBlock() : children(0)
{
    unk1C = 0;
    technique14 = 0;
    flag18 = true;
}

// From src/Rendering/0x005076C0_Graphics_MaterialLogicBlock_AddChild.cpp
// FUNCTION: 0x005076C0
void Graphics::MaterialLogicBlock::AddChild(unsigned int child)
{
    if (child != 0) {
        children.push_back(child);
    }
}




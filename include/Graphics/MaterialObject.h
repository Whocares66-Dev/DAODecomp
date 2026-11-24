#pragma once
// Graphics::MaterialObject, from the exe (dev/2026-11-24-cluster-SP.md, SP5): 0x158 bytes, RTTI: the SynchSafePointerList
// base (virtual, its base at +0x120, vftable 0x00AF41C4) and IMemoryFootprint (vftable 0x00AF41D0). Fields and the
// instruction behind each are in the address library's structs.csv (handle +8 ... declaredTextures +0x10C).
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include "Graphics/TextureParameterMap.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Math/Float4.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"

template<> void std::vector<Graphics::MaterialTextureDeclaration>::_Tidy();  // 0x004FFE60, out of line
template<> inline ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::~ECDynArray() {}  // the exe calls vector::_Tidy 0x004FFE60 itself
template<> ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::ECDynArray(unsigned int);  // 0x00500BB0, out of line

// Out of line in the exe, the default taken by value (ret 0x10): 0x00501F00 builds the array default with
// ECDynArray(0) and operator=, 0x005010F0 copy-constructs the 16-byte default (0x00933D70).
template<> Map<unsigned int, ECBase::ECDynArray<Math::Float4> >::Map(ECBase::ECDynArray<Math::Float4>);
template<> Map<unsigned int, Math::Float4>::Map(Math::Float4);

namespace Graphics {
class MaterialObject : public Multithreading::SynchSafePointerList<MaterialObject>, public IMemoryFootprint {
public:
    MaterialObject(void* resourceContext);                      // 0x00502220
    virtual ~MaterialObject();                                  // 0x00502430
    virtual void GetMemoryFootprint(int*, int*);                // 0x004FF470
    virtual void CollectResourceFootprint(void*);               // 0x004FEFD0
    void ClearParameters();                                     // 0x00501A50
    static unsigned int s_nextId;                               // 0x00C310BC
    static int s_instanceCount;                                 // 0x00C310C0

    Multithreading::SynchSafePointer<int> handle;               // +0x08
    unsigned char field10;                                      // +0x10 (set to 1)
    unsigned int field14;                                       // +0x14
    int field18;                                                // +0x18 (-1)
    ECBase::ECString name1C, name38, name54;                    // +0x1C, +0x38, +0x54
    unsigned int materialId;                                    // +0x70
    unsigned int semantic;                                      // +0x74
    TextureParameterMap textureDefaults;                        // +0x78
    Map<unsigned int, ECBase::ECDynArray<Math::Float4> > vector4ArrayDefaults;  // +0x90
    Map<unsigned int, Math::Float4> vector4Defaults;        // +0xB0
    Map<unsigned int, float> floatDefaults;                     // +0xD0
    Map<unsigned int, unsigned int> soundTypeDefaults;          // +0xE4
    Map<unsigned int, void*> matrixDefaults;                    // +0xF8
    ECBase::ECDynArray<MaterialTextureDeclaration> declaredTextures;  // +0x10C
    unsigned int serial;                                        // +0x11C
};
}

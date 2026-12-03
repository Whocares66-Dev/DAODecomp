#pragma once
// GUI::HeadPreset (sizeof 0x60): the morph state of a paperdoll head, a class
// (the address library names its constructor 0x007BFD80, destructor 0x007BC080
// and the nested element types
// HeadPreset::ModelWeight/MaterialValue/MaterialVector/ Texture).
// GUIPaperdoll+0x1E4 points at one. Each array is an ECDynArray
// (ECDynArray<element>(unsigned) 0x007B7550 etc.).
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include "Multithreading/SynchSafePointer.h"
#include <stddef.h>

namespace GraphicsStructures
{
class ObjectBlueprint;
}

namespace GUI
{
class HeadPreset
{
  public:
    // A morph target and its weight (0xC bytes: ECDynArray<ModelWeight>::At
    // 0x007B2780 strides 12).
    struct ModelWeight
    {
        Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> handle; // +0x0
        float weight;                                                                 // +0x8
    };
    // A material float parameter (0x40 bytes: vector<MaterialValue>::push_back
    // 0x00800820 advances 0x40).
    struct MaterialValue
    {
        ECBase::ECString name;  // +0x0
        ECBase::ECString value; // +0x1C
        int component;          // +0x38
        float weight;           // +0x3C
    };
    // A material vector parameter (0x4C bytes: push_back 0x008008B0 advances
    // 0x4C).
    struct MaterialVector
    {
        MaterialVector() : vector(Math::VectorUA4f::Uninitialized)
        {
        }
        explicit MaterialVector(Math::VectorUA4f::Initialization init) : vector(init)
        {
        }
        ECBase::ECString material;  // +0x0
        ECBase::ECString parameter; // +0x1C
        int component;              // +0x38
        Math::VectorUA4f vector;    // +0x3C
    };
    // A texture parameter (0x54 bytes: push_back 0x00800950 advances 0x54).
    struct Texture
    {
        ECBase::ECString part;      // +0x0
        ECBase::ECString parameter; // +0x1C
        ECBase::ECString texture;   // +0x38
    };

    HeadPreset();  // 0x007BFD80
    ~HeadPreset(); // 0x007BC080

    ECBase::ECDynArray<ECBase::ECString> names;   // +0x00
    ECBase::ECDynArray<ECBase::ECString> names2;  // +0x10
    ECBase::ECDynArray<ModelWeight> weights;      // +0x20
    ECBase::ECDynArray<MaterialValue> values;     // +0x30
    ECBase::ECDynArray<MaterialVector> materials; // +0x40
    ECBase::ECDynArray<Texture> textures;         // +0x50
};
} // namespace GUI
typedef char GUI__HeadPreset_size[sizeof(GUI::HeadPreset) == 0x60 ? 1 : -1];
typedef char GUI__HeadPreset_ModelWeight_size[sizeof(GUI::HeadPreset::ModelWeight) == 0xC ? 1 : -1];
typedef char GUI__HeadPreset_MaterialValue_size[sizeof(GUI::HeadPreset::MaterialValue) == 0x40 ? 1 : -1];
typedef char GUI__HeadPreset_MaterialVector_size[sizeof(GUI::HeadPreset::MaterialVector) == 0x4C ? 1 : -1];
typedef char GUI__HeadPreset_Texture_size[sizeof(GUI::HeadPreset::Texture) == 0x54 ? 1 : -1];
typedef char GUI__HeadPreset_off_textures[offsetof(GUI::HeadPreset, textures) == 0x50 ? 1 : -1];

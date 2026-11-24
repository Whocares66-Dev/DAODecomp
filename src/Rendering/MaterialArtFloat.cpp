#include "../../include/Graphics/MaterialArtFloat.h"

class String {
public:
    float WideToFloat();

};


// SAMEUNIT: the exe keeps `this` in edx across the call to MaterialArtParameter's constructor 0x0050F250, so its
// body is visible here: the original compiled 0x0050F070..0x0050F670 (MaterialArtParameter, Float, Matrix4x4f,
// Texture, Vector4f) as one unit. Until those files are regrouped, this copy keeps it in the unit.
__declspec(noinline) Graphics::MaterialArtParameter::MaterialArtParameter() : unk4(false), nameId(0), valid(true) {}

// From src/Rendering/0x0050F180_Graphics_MaterialArtFloat_SetDefault.cpp
// FUNCTION: 0x0050F180
void Graphics::MaterialArtFloat::SetDefault(void* text)
{
    unk10 = ((String*)text)->WideToFloat();
    unk4 = true;
}

// From src/Rendering/0x0050F1A0_Graphics_MaterialArtFloat_SetMin.cpp
// FUNCTION: 0x0050F1A0
void Graphics::MaterialArtFloat::SetMin(void* text)
{
    min = ((String*)text)->WideToFloat();
}

// From src/Rendering/0x0050F1C0_Graphics_MaterialArtFloat_SetMax.cpp
// FUNCTION: 0x0050F1C0
void Graphics::MaterialArtFloat::SetMax(void* text) {
    unk18 = ((String*)text)->WideToFloat();
}

// From src/Rendering/0x0050F1E0_Graphics_MaterialArtFloat_GetMax.cpp
// FUNCTION: 0x0050F1E0
float Graphics::MaterialArtFloat::GetMax()
{
    return unk18;
}

// From src/Rendering/0x0050F1F0_Graphics_MaterialArtFloat_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F1F0
void Graphics::MaterialArtFloat::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x1c;
}

// From src/Rendering/0x0050F270_Graphics_MaterialArtFloat_MaterialArtFloat.cpp
// FUNCTION: 0x0050F270
Graphics::MaterialArtFloat::MaterialArtFloat()
{
    unk10 = 1.0f;
    unk14 = 0.0f;
    unk18 = 1.0f;
}

// From src/Rendering/0x0050F2E0_Graphics_MaterialArtFloat_Validate.cpp
// FUNCTION: 0x0050F2E0
bool Graphics::MaterialArtFloat::Validate()
{
    valid = MaterialArtParameter::Validate();
    if (!(unk14 <= unk10) || !(unk10 <= unk18)) {
        valid = false;
    }
    return valid;
}

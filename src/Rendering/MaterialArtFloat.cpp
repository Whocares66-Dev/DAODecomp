#include "../../include/Graphics/MaterialArtFloat.h"

class String {
public:
    float WideToFloat();

};

__declspec(noinline) Graphics::MaterialArtParameter::MaterialArtParameter() : flag4(false), name(0) {}

// From src/Rendering/0x0050F180_Graphics_MaterialArtFloat_SetDefault.cpp
// FUNCTION: 0x0050F180
void Graphics::MaterialArtFloat::SetDefault(void* text)
{
    unk10 = ((String*)text)->WideToFloat();
    flag4 = true;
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
void Graphics::MaterialArtFloat::GetMemoryFootprint(unsigned int* own, unsigned int* children)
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

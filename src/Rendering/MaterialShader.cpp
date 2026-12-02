#include "Graphics/MaterialShader.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"

// From src/Rendering/0x004FCCE0_Graphics_MaterialShader_MaterialShader.cpp
namespace Graphics
{
// FUNCTION: 0x004FCCE0
MaterialShader::~MaterialShader()
{
}
} // namespace Graphics

// From src/Rendering/0x0050D8F0_Graphics_MaterialShader_MaterialShader.cpp
namespace Graphics
{
// FUNCTION: 0x0050D8F0
MaterialShader::MaterialShader(const ECBase::ECString *n, int kind) : name(*n)
{
    valid = 1;
    serial = s_nextSerial;
    s_nextSerial = s_nextSerial + 1;
    driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
}
} // namespace Graphics

int Graphics::MaterialShader::s_nextSerial;

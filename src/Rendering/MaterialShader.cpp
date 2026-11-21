#include "../../include/Graphics/MaterialShader.h"

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual int slot7();
};
}

// From src/Rendering/0x004FCCE0_Graphics_MaterialShader_MaterialShader.cpp
namespace Graphics {
// FUNCTION: 0x004FCCE0
MaterialShader::~MaterialShader() {}
}

// From src/Rendering/0x0050D8F0_Graphics_MaterialShader_MaterialShader.cpp
namespace Graphics {
// FUNCTION: 0x0050D8F0
MaterialShader::MaterialShader(std::wstring* n, int kind) : name(*n) {
    flag28 = 1;
    serial2c = s_nextSerial;
    s_nextSerial = s_nextSerial + 1;
    field20 = D3DDriver::D3DGraphicsDriverManager::Get()->slot7();
}
}

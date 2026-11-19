// Candidate for 0x0046AFE0 Renderer::LightGroup::ClearKeepStorage.

namespace Renderer {
class LightGroup {
public:
    void Clear(unsigned char freeStorage);
    void ClearKeepStorage();
};
}

// FUNCTION: 0x0046AFE0
void Renderer::LightGroup::ClearKeepStorage()
{
    Clear(0);
}

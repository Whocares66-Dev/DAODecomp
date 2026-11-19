namespace Renderer {
namespace ShadowMaps {
int IsEnabled();
}
}

namespace Renderer {
class SSShadowsEnabled {
public:
    static int IsEnabled();
};
}
// FUNCTION: 0x0046F660
int Renderer::SSShadowsEnabled::IsEnabled()
{
    return Renderer::ShadowMaps::IsEnabled();
}

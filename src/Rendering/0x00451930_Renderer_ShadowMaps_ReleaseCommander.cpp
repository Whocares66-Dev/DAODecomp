// Candidate for 0x00451930 Renderer::ShadowMaps::ReleaseCommander.

class IPartitionUmbraCommander {
public:
    virtual void unk0(int flag);
};

extern IPartitionUmbraCommander* g_pIPartitionUmbraCommander;

namespace Renderer {
namespace ShadowMaps {

// FUNCTION: 0x00451930
void __cdecl ReleaseCommander()
{
    if (g_pIPartitionUmbraCommander) {
        g_pIPartitionUmbraCommander->unk0(1);
        g_pIPartitionUmbraCommander = 0;
    }
}

}
}

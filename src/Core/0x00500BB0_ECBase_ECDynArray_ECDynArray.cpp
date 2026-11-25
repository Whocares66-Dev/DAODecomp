#include <vector>
#include "ECBase/ECDynArray.h"
struct WStringPair {
    int pad[16];
    WStringPair();
};
namespace Graphics {
struct MaterialTextureRequest : WStringPair {
    MaterialTextureRequest(const MaterialTextureRequest&);
    MaterialTextureRequest() {}
    ~MaterialTextureRequest();
};
}


// FUNCTION: 0x00500BB0
ECBase::ECDynArray<Graphics::MaterialTextureRequest>::ECDynArray(unsigned int count) {
    if (count > 0)
        resize(count, Graphics::MaterialTextureRequest());
}

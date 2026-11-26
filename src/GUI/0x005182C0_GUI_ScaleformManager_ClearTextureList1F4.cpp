// Candidate for 0x005182C0 GUI::ScaleformManager::ClearTextureList1F4. Check: python tools/daocheck.py <this file>
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"

class GfxTexture;
// the out-of-line Clear(bool) of the synch-safe pointer array (0x004F7F00)
template<> void ECBase::ECDynArray<Multithreading::SynchSafePointer<GfxTexture> >::Clear(bool release);

namespace GUI {
class ScaleformManager {
public:
    int pad0[0x1f4 / 4];
    ECBase::ECDynArray<Multithreading::SynchSafePointer<GfxTexture> > iconAtlasTextures;
    void ClearTextureList1F4();
};
}

// FUNCTION: 0x005182C0
void GUI::ScaleformManager::ClearTextureList1F4() {
    iconAtlasTextures.Clear(false);
}

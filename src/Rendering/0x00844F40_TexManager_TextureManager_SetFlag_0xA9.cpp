// Candidate for 0x00844F40 TexManager::TextureManager::SetFlag_0xA9.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern ECBase::ECString g_gpuMemoryOverTextureName;

namespace TexManager {

class TextureManager {
public:
    int pad0[0xa8 / 4];
    unsigned char unkA8;
    unsigned char flagA9;
    void SetFlag_0xA9(unsigned char flag, const wchar_t* name);
};

}

// FUNCTION: 0x00844F40
void TexManager::TextureManager::SetFlag_0xA9(unsigned char flag, const wchar_t* name) {
    this->flagA9 = flag;
    if (name != 0) {
        g_gpuMemoryOverTextureName.Assign(name);
    }
}

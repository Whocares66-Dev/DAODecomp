// Candidate for 0x00844F40 TexManager::TextureManager::SetFlag_0xA9.

namespace ECBase {
class ECString {
public:
    int pad0[7];
    void Assign(void* s);
};
}

extern ECBase::ECString g_gpuMemoryOverTextureName;

namespace TexManager {

class TextureManager {
public:
    int pad0[0xa8 / 4];
    unsigned char unkA8;
    unsigned char flagA9;
    void SetFlag_0xA9(unsigned char flag, void* name);
};

}

// FUNCTION: 0x00844F40
void TexManager::TextureManager::SetFlag_0xA9(unsigned char flag, void* name) {
    this->flagA9 = flag;
    if (name != 0) {
        g_gpuMemoryOverTextureName.Assign(name);
    }
}

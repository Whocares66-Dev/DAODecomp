// Candidate for 0x00844F70 TexManager::TextureManager::SetMipSkip.

namespace TexManager {

class TextureManager {
public:
    int pad0[0xac / 4];
    int mipSkip;
    void SetMipSkip(int mipSkip);
};

}

// FUNCTION: 0x00844F70
void TexManager::TextureManager::SetMipSkip(int mipSkip) {
    if (this->mipSkip != mipSkip) {
        this->mipSkip = mipSkip;
    }
}

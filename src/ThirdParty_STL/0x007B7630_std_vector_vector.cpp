#include <vector>
namespace GUI {
class HeadPreset {
public:
    struct Texture {
        Texture();
        Texture(const Texture&);
        ~Texture();
        int unk0[21];
    };
};
class MorphTextureParamList : public std::vector<HeadPreset::Texture> {
public:
    MorphTextureParamList(unsigned int n);
};
}
// FUNCTION: 0x007B7630
GUI::MorphTextureParamList::MorphTextureParamList(unsigned int n) {
    if (n > 0)
        resize(n, HeadPreset::Texture());
}

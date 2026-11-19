// Candidate for 0x00800800 GUI::MorphTextureParamList::operator=. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
namespace HeadPreset {
struct Texture {};
}
}

namespace std {
template <class T>
struct vector {
    void* operator=(void* other);
};
}

namespace GUI {
class MorphTextureParamList : public std::vector<HeadPreset::Texture> {
public:
    void* operator=(void* other);
};
}

// FUNCTION: 0x00800800
void* GUI::MorphTextureParamList::operator=(void* other) {
    std::vector<HeadPreset::Texture>::operator=(other);
    return this;
}

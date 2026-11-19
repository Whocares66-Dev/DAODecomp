// Candidate for 0x006257A0 GUI::GUICommunityFeatures::Clone.

namespace GUI {
class GUICommunityFeatures {
public:
    char pad0[0x1cc];
    GUICommunityFeatures(const GUICommunityFeatures& other);
    void* Clone();
};
}

// FUNCTION: 0x006257A0
void* GUI::GUICommunityFeatures::Clone()
{
    return new GUICommunityFeatures(*this);
}

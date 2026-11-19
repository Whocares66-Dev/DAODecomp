// Candidate for 0x00461F20 Renderer::LightList::AdvanceGroupFades.

namespace Renderer {
class LightGroup {
public:
    int AdvanceFades(unsigned char force);
};

class LightList {
public:
    static int __stdcall AdvanceGroupFades(LightGroup* group, bool atOnce);
};
}

// FUNCTION: 0x00461F20
int __stdcall Renderer::LightList::AdvanceGroupFades(LightGroup* group, bool atOnce) {
    return group->AdvanceFades(atOnce);
}

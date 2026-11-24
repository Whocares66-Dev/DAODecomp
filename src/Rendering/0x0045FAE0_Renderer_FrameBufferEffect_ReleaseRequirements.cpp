#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
    void ReleaseRequirements();
    void SetEnabled(bool enabled);
    void UpdateDependencies(unsigned flags);
private:
    unsigned char enabled;
    int pad8[(0x60 - 8) / 4];
    ECBase::ECDynArray<FrameBufferEffect*> dependents;
    ECBase::ECDynArray<FrameBufferEffect*> requirements;
};
}
// FUNCTION: 0x0045FAE0
void Renderer::FrameBufferEffect::ReleaseRequirements() {
    unsigned count = requirements.size();
    for (unsigned i = 0; i < count; ++i) {
        FrameBufferEffect* req = (*requirements.GetOrDefault(i));
        unsigned dcount = req->dependents.size();
        unsigned j = 0;
        unsigned char any = 0;
        do {
            if (j < dcount) {
                FrameBufferEffect* d = (*req->dependents.GetOrDefault(j));
                if (d != this) any |= d->enabled;
                ++j;
            } else {
                break;
            }
        } while (!any);
        if (!any) {
            req->SetEnabled(false);
            req->UpdateDependencies(2);
        }
    }
}

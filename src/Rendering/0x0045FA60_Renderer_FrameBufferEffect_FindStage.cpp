#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
// Bind stage members to the standard types already provided by ECString.h.
namespace Renderer { namespace StageHeaderStd = ::std; }
#define std StageHeaderStd
#include "Renderer/FrameBufferStage.h"  // verified class header (tools/adopt.py)
#undef std
namespace ECBase {

}
void __cdecl _invalid_parameter_noinfo();
namespace Renderer {

class FrameBufferEffect {
public:
    FrameBufferStage* FindStage(const ECBase::ECString& name);
    unsigned size() const {
        FrameBufferStage** f = stagesFirst;
        return f == 0 ? 0 : (unsigned)(stagesLast - f);
    }
    bool empty() const { return size() == 0; }
    __forceinline FrameBufferStage** data() {
        FrameBufferStage** f = stagesFirst;
        if (!empty()) {
            if (f > stagesLast) _invalid_parameter_noinfo();
            if (f >= stagesLast) _invalid_parameter_noinfo();
            return f;
        } else {
            return 0;
        }
    }
private:
    int pad0[10];
    FrameBufferStage** stagesFirst;
    FrameBufferStage** stagesLast;
};
}
// FUNCTION: 0x0045FA60
Renderer::FrameBufferStage* Renderer::FrameBufferEffect::FindStage(const ECBase::ECString& name) {
    unsigned count = size();
    FrameBufferStage** base = data();
    for (unsigned i = 0; i < count; ++i) {
        ECBase::ECString* stageName = static_cast<ECBase::ECString*>(&base[i]->name);
        if (*stageName == name) return base[i];
    }
    return 0;
}


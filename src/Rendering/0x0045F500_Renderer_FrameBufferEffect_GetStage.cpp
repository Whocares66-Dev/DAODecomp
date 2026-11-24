#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo(void);


namespace Renderer {

class FrameBufferStage;

class FrameBufferEffect {
public:
    void* GetStage(unsigned int index);
private:
    int pad0[9];
    ECBase::ECDynArray<FrameBufferStage*> stages;
};

}

// FUNCTION: 0x0045F500
void* Renderer::FrameBufferEffect::GetStage(unsigned int index) {
    if (index < stages.size()) {
        return (*stages.GetOrDefault(index));
    }
    return 0;
}

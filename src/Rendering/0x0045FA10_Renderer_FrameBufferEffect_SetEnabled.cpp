#include <windows.h>
#include <string.h>

namespace Renderer {

class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
    virtual void Run(unsigned int mode);
    void UpdateDependencies(unsigned int flags);
    void SetEnabled(bool enabled);
private:
    unsigned char enabled;
    char pad1[0x88 - 0x5];
};

}

// FUNCTION: 0x0045FA10
void Renderer::FrameBufferEffect::SetEnabled(bool enabled) {
    unsigned char old = this->enabled;
    this->enabled = enabled;
    if (!enabled) {
        if (old) {
            Run(1);
            UpdateDependencies(2);
        }
    } else {
        if (!old) {
            Run(0);
            UpdateDependencies(1);
        }
    }
}

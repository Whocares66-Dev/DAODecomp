#include <windows.h>

namespace Umbra {
class ReferenceCount {
public:
    void* getUserPointer();
    void release();
};
}

namespace ECMemory {
void operator_delete(void* p);
}

namespace Renderer {
struct UmbraBinding {
    int unk0;
    Umbra::ReferenceCount* ref;
};

class EclipseUmbraScene {
public:
    static void __stdcall ReleaseUmbraBinding(void* binding);
};
}

// FUNCTION: 0x00466840
void __stdcall Renderer::EclipseUmbraScene::ReleaseUmbraBinding(void* binding)
{
    Renderer::UmbraBinding* b = (Renderer::UmbraBinding*)binding;
    if (b != 0) {
        Umbra::ReferenceCount* rc = b->ref;
        if (rc != 0) {
            void* p = rc->getUserPointer();
            if (p != 0) {
                ECMemory::operator_delete(p);
            }
            rc->release();
            b->ref = 0;
        }
    }
}

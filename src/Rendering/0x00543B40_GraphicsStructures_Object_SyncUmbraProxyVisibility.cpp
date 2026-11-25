#include "GraphicsStructures/Object.h"
namespace Umbra {
class Object {
public:
    void set(int key, bool value);
};
}

struct UmbraProxy {
    Umbra::Object* first;
    Umbra::Object* second;
    int pad;
    unsigned char flag;
};



// FUNCTION: 0x00543B40
void GraphicsStructures::Object::SyncUmbraProxyVisibility()
{
    UmbraProxy* p = (UmbraProxy *)(umbraProxy);
    if (p == 0) {
        return;
    }
    bool visible = (flags & 1) != 0 && (flags & 2) == 0;
    bool shadow = (flags & 0x4000) == 0x4000;
    p->first->set(0, visible);
    if (p->flag != 0) {
        p->first->set(8, shadow);
    }
    if (p->second != 0) {
        bool both = visible && shadow;
        p->second->set(0, both);
    }
}

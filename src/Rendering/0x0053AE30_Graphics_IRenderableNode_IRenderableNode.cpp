#include "Umbra/ReferenceCount.h"
#include <vector>
#include "Graphics/IRenderableNode.h"
#include <windows.h>







struct UmbraBlock {
    Umbra::ReferenceCount* a;
    Umbra::ReferenceCount* b;
    Umbra::ReferenceCount* c;
};

// FUNCTION: 0x0053AE30
Graphics::IRenderableNode::~IRenderableNode()
{
    UmbraBlock* p = (UmbraBlock*)this->umbraBlock;
    if (p != 0) {
        Umbra::ReferenceCount* a = p->a;
        if (a != 0) {
            void* u = a->getUserPointer();
            operator delete(u);
            a->setUserPointer(0);
            a->release();
        }
        if (p->b != 0) {
            void* u = p->b->getUserPointer();
            if (u != 0) {
                operator delete(u);
            }
            p->b->release();
            p->b = 0;
        }
        if (p->c != 0) {
            p->c->release();
        }
        operator delete(p);
    }
    this->umbraBlock = 0;
}

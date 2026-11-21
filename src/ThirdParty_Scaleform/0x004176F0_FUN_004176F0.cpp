#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

class GWaitable : public GRefCountBaseImpl {
public:
    class HandlerArray { public: void Release() throw(); };
    HandlerArray* handlers;
    virtual ~GWaitable() throw();
};
// Forwards destruction to the handler array, then the ref-count base.
// FUNCTION: 0x004176F0
GWaitable::~GWaitable() {
    if (handlers)
        handlers->Release();
}

namespace ECMemory { void __cdecl Free(void*); }
namespace GRenderer {
class EventHandler {
public:
    virtual ~EventHandler() {}
    virtual void vf04() = 0;
    EventHandler* DeletingDestructor(unsigned char flags);
};
}
// FUNCTION: 0x009724D0
GRenderer::EventHandler* GRenderer::EventHandler::DeletingDestructor(unsigned char flags) {
    this->EventHandler::~EventHandler();
    if (flags & 1) ECMemory::Free(this);
    return this;
}

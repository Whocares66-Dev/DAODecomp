namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Renderer {
class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    int pad0[2];
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    static void* __stdcall LockBuffer(ThreadedGraphicsDriver* self, unsigned int offset, unsigned int size, unsigned int flags);
};
}

typedef unsigned int (__thiscall *SlotA)(void*);

// FUNCTION: 0x00A22E60
void* __stdcall ::Renderer::ThreadedGraphicsDriver::LockBuffer(ThreadedGraphicsDriver* self, unsigned int offset, unsigned int size, unsigned int flags)
{
    self->unk10 = offset;
    self->unk14 = flags;
    unsigned int r;
    switch (flags & 2) {
    case 0:
        self->unk0C = size;
        r = ((SlotA)(*(void***)self)[6])(self);
        break;
    default:
        self->unk0C = size;
        r = ((SlotA)(*(void***)self)[6])(self);
        break;
    }
    return (void*)(r + offset);
}

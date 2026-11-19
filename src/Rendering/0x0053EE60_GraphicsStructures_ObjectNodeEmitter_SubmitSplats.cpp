class SplatRenderer {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void Submit(void* a, void* b, int c);
};

class SplatObject {
public:
    SplatRenderer* renderer;
    void* data;
    int pad8[(0x10 - 8) / 4];
    int unk10;
};

namespace GraphicsStructures {

class ObjectNodeEmitter {
public:
    int pad0[0x4d8 / 4];
    SplatObject* splatObject;
    void SubmitSplats(void* drawContext);
};

}

// FUNCTION: 0x0053EE60
void GraphicsStructures::ObjectNodeEmitter::SubmitSplats(void* drawContext)
{
    SplatObject* s = splatObject;
    if (s != 0 && s->unk10 != 0) {
        s->renderer->Submit(s->data, drawContext, 1);
    }
}

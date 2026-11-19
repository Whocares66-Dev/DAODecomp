namespace Renderer {

class FBFloat32Resource {
public:
    int pad0;
    int type4;
};

class FrameBufferInstruction {
public:
    FrameBufferInstruction() : enabled(0), pad8(3) {}
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int pad8;
};

class FBIAssignFloat32ToResource : public FrameBufferInstruction {
public:
    FBIAssignFloat32ToResource(FBFloat32Resource* resource, float value);
    virtual void Execute();
    FBFloat32Resource* target;
    float value;
};

}

// FUNCTION: 0x0045D3C0
Renderer::FBIAssignFloat32ToResource::FBIAssignFloat32ToResource(FBFloat32Resource* resource, float value)
{
    if (resource->type4 != 3) {
        this->enabled = 0;
        return;
    }
    this->target = resource;
    this->value = value;
    this->enabled = 1;
}

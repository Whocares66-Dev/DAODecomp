namespace Renderer {

class FBFloat32Resource {
public:
    void SetValue(float value);
};

class FrameBufferInstruction {
public:
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
};

class FBIAssignFloat32ToResource : public FrameBufferInstruction {
public:
    virtual void Execute();
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int pad8;
    FBFloat32Resource* target;
    float value;
};

}

// FUNCTION: 0x0045F380
void Renderer::FBIAssignFloat32ToResource::Execute()
{
    if (this->enabled != 0) {
        float v = this->value;
        this->target->SetValue(v);
    }
}

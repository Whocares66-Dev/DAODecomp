namespace Renderer {

class FBFloat32Resource {
public:
    int pad0[10];
    bool dirty;
    float value;
    int pad30[4];
    int pad40;
    float rampCurrent;
    int pad48[3];
    bool rampActive;
    float GetValue();
};

float FBFloat32Resource::GetValue()
{
    if (rampActive)
        return rampCurrent;
    return value;
}

class FrameBufferInstruction {
public:
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
};

class FBIAssignFloat32FromResource : public FrameBufferInstruction {
public:
    virtual void Execute();
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int unk8;
    float* target;
    FBFloat32Resource* resource;
};

}

// FUNCTION: 0x0045F490
void Renderer::FBIAssignFloat32FromResource::Execute()
{
    if (this->enabled != 0) {
        *this->target = this->resource->GetValue();
    }
}

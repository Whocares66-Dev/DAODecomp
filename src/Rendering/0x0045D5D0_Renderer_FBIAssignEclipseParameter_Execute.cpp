namespace Renderer {

struct EclipseSource {
    int pad0[12];
    float value;
};

class FBIAssignEclipseParameter {
public:
    void Execute();
    int unk0;
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int unk8;
    float* target;
    EclipseSource* source;
};

}

// FUNCTION: 0x0045D5D0
void Renderer::FBIAssignEclipseParameter::Execute()
{
    if (this->enabled != 0) {
        *this->target = this->source->value;
    }
}

// Candidate for 0x0045D4D0 Renderer::FBIAssignFloat32::Execute.

namespace Renderer {

class FBIAssignFloat32 {
public:
    void Execute();
    int unk0;
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int pad8;
    float* target;
    float value;
};

}

// FUNCTION: 0x0045D4D0
void Renderer::FBIAssignFloat32::Execute()
{
    if (this->enabled != 0) {
        *this->target = this->value;
    }
}

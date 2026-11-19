namespace Math {

class VectorUA4f {
public:
    VectorUA4f(const void* src);
};

}

namespace Renderer {

class FBIAssignVector4fFromResource {
public:
    void Execute();
    int unk0;
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int unk8;
    Math::VectorUA4f* dest;
    char* srcBase;
};

}

// FUNCTION: 0x0045D6D0
void Renderer::FBIAssignVector4fFromResource::Execute()
{
    if (this->enabled != 0) {
        this->dest->VectorUA4f::VectorUA4f(this->srcBase + 0x2c);
    }
}

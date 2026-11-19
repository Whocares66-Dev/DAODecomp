// Candidate for 0x00550500 GraphicsStructures::Array<GraphicsStructures::SpriteParticle>::~Array.

void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (__thiscall* dtor)(void*));
void operator delete(void* p);

namespace Stub {
void NoOp(void* p);
}

namespace GraphicsStructures {
class Array {
public:
    ~Array();
private:
    void* unk0;
};
}

// FUNCTION: 0x00550500
GraphicsStructures::Array::~Array()
{
    if (unk0 != 0) {
        int* hdr = (int*)unk0 - 4;
        __ehvec_dtor(unk0, 0x80, hdr[0], (void (__thiscall*)(void*))Stub::NoOp);
        operator delete(hdr);
    }
}

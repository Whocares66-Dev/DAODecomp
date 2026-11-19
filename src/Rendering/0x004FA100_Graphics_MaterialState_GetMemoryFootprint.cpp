namespace std {
template <class T>
struct vector {
    T* first;
    T* last;
    T* end;
};
}

struct MaterialSamplerState {
    int pad[17];
};

class Stub {
public:
    int GetVectorByteSize_0x8();
};

namespace Graphics {
struct MaterialState {
    char pad0[4];
    int* unk4;
    char pad1[0x14];
    int unk1C;
    char pad2[0xc];
    std::vector<void*> deviceStates;
    char pad3[4];
    std::vector<MaterialSamplerState> samplerStates;

    void GetMemoryFootprint(int* main, int* other);
};
}

// FUNCTION: 0x004FA100
void Graphics::MaterialState::GetMemoryFootprint(int* main, int* other)
{
    *main = 0;
    *other = 0;
    Stub* s = (Stub*)((char*)this + 4 + unk4[1]);
    *main += s->GetVectorByteSize_0x8() + 0x9c;
    *main = *main + unk1C * 2;
    int dc;
    if (deviceStates.first == 0) {
        dc = 0;
    } else {
        dc = ((int)deviceStates.last - (int)deviceStates.first) >> 3;
    }
    MaterialSamplerState* sf = samplerStates.first;
    int sc = (int)sf;
    if (sf != 0) {
        sc = ((int)samplerStates.last - (int)sf) / 0x44;
    }
    *main = *main + dc * 8 + sc * 0x44;
}

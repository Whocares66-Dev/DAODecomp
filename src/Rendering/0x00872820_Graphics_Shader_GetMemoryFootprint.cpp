namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(void* obj, unsigned int bytes);
};

typedef void (__thiscall *ShaderQueryFn)(void* self, void* obj, int flags, unsigned int* out);

struct ShaderTokenVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void* slot4;
};

class ShaderHolder {
public:
    ShaderTokenVtable* vftablePtr;
};

class Shader {
public:
    void GetMemoryFootprint(MemoryFootprintTally* tally);
private:
    int pad0[5];              // 0x00..0x13
    void* unk14;              // 0x14
    ShaderHolder* unk18;      // 0x18
};
}

// FUNCTION: 0x00872820
void Graphics::Shader::GetMemoryFootprint(MemoryFootprintTally* tally)
{
    if (unk14 != 0 && unk18 != 0) {
        unsigned int local = 0;
        ShaderTokenVtable* vt = unk18->vftablePtr;
        ((ShaderQueryFn)vt->slot4)(vt, unk18, 0, &local);
        tally->Add(unk18, local);
    }
}

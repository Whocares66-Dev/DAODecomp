extern "C" void* memset(void* dst, int value, unsigned int count);

class Stub {
public:
    Stub* GetDword_0x0();
    unsigned GetDword_0x4C();
};

namespace Graphics {
class MaterialStateManager {
public:
    void BeginState(void* state);
    int pad0[1];
    int pad4[4];
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int pad28[27];
    void* unk94;
    void* unk98;
    int pad9C[0x54C / 4];
    void* unk5E8;
    void* unk5EC;
};
}

// FUNCTION: 0x004FBB30
void Graphics::MaterialStateManager::BeginState(void* state)
{
    void* t;
    void* u;
    if (unk1C != 0) {
        if (((Stub*)state)->GetDword_0x0()->GetDword_0x4C() == ((Stub*)&unk1C)->GetDword_0x0()->GetDword_0x4C()) {
            if (unk24 == *(unsigned short*)((char*)((Stub*)state)->GetDword_0x0() + 0x50)) {
                return;
            }
        }
    }
    t = unk98;
    unk98 = unk94;
    unk94 = t;
    memset(t, 0, 0x33);
    u = unk5EC;
    unk5EC = unk5E8;
    unk5E8 = u;
    memset(u, 0, 0xc0);
}

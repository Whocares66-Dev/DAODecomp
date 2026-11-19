namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace Graphics {
class MaterialPass {
public:
    void SetStateOverride(void* stateHandle);
};

class MaterialPassStateArray {
public:
    int unk0;
    unsigned count;
    void* GetDword_0x0();
};

class MaterialStateOverride {
public:
    int mode;
    int unk4[4];
    void* builtForTechnique;
    void* instance;
    unsigned char dirty;
    unsigned char pad1d[3];
    MaterialPassStateArray passBindings;
    void Rebuild();
    void Apply();
};
}

// FUNCTION: 0x004F5720
void Graphics::MaterialStateOverride::Apply()
{
    if (instance != 0 && dirty != 0) {
        if (builtForTechnique != ((SmartData::Attribute*)instance)->Get()) {
            Rebuild();
            if (builtForTechnique == 0) {
                return;
            }
        }
        unsigned n = passBindings.count;
        void* base = passBindings.GetDword_0x0();
        if (n > 0) {
            unsigned* p = (unsigned*)base;
            do {
                ((MaterialPass*)*p)->SetStateOverride(p + 1);
                p = p + 3;
                n = n - 1;
            } while (n != 0);
        }
        pad1d[0] = 1;
    }
}

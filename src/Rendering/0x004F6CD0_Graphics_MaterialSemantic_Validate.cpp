class GEvent {
public:
    bool IsSignaled() const;
};

namespace Graphics {

class MaterialSemantic {
public:
    bool Validate();
    int pad0[6];
    int unk18;
    int pad1;
    GEvent* unk20;
    void* unk24;
    int pad2[4];
    bool unk38;
};

}


// FUNCTION: 0x004F6CD0
bool Graphics::MaterialSemantic::Validate()
{
    bool result = false;
    if (unk18 == 0)
        unk38 = false;
    if (unk20 == 0 || !unk20->IsSignaled())
        unk38 = false;
    if (unk24 == 0)
        unk38 = result;
    else
        result = unk38;
    return result;
}






namespace Graphics {

class MaterialArtParameter {
public:
    virtual ~MaterialArtParameter();
    int unk4;
    unsigned int nameId;  // at +8
    bool valid;           // at +0xC
    bool Validate();
};

class MaterialArtFloat : public MaterialArtParameter {
public:
    virtual void vf24();
    virtual float GetMax();
    virtual void vf2C();
    virtual ~MaterialArtFloat();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void GetType();
    virtual void SetDefault(void* text);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    float unk10;
    float unk14;
    float unk18;
};

}

// FUNCTION: 0x0050F2E0
bool Graphics::MaterialArtFloat::Validate()
{
    valid = MaterialArtParameter::Validate();
    if (!(unk14 <= unk10) || !(unk10 <= unk18)) {
        valid = false;
    }
    return valid;
}

namespace Graphics {
class Shader {
public:
    bool IsValid() const;
private:
    int pad0[4];   // 0x00..0x0F
    bool unk10;    // 0x10
    int unk14;     // 0x14
    int unk18;     // 0x18
};
}

// FUNCTION: 0x008740B0
bool Graphics::Shader::IsValid() const
{
    if (unk10 != 0) {
        return false;
    }
    return unk18 != 0 ? true : false;
}

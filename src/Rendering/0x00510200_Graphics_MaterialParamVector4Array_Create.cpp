namespace Graphics {
class MaterialParam {
public:
    MaterialParam(int kind);
    virtual ~MaterialParam();
    int pad04[7];
    int usage20;
};

class MaterialParamVector4Array : public MaterialParam {
public:
    MaterialParamVector4Array(const void* name);
    static void* Create(const void* name);
};
}

// FUNCTION: 0x00510200
void* Graphics::MaterialParamVector4Array::Create(const void* name)
{
    return new MaterialParamVector4Array(name);
}

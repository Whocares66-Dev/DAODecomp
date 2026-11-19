// Candidate for 0x00507700 Graphics::MaterialObjectBuilderXML2::TakeMaterialObject.

namespace Graphics {

class MaterialObject {
public:
    bool ApplyMaterialDefaults();
};

class MaterialObjectBuilderXML2 {
public:
    virtual ~MaterialObjectBuilderXML2();
    MaterialObject* materialObject;
    int pad1[4];
    bool hasObject;
    MaterialObject* TakeMaterialObject();
};

}

// FUNCTION: 0x00507700
Graphics::MaterialObject* Graphics::MaterialObjectBuilderXML2::TakeMaterialObject()
{
    if (!this->hasObject) {
        return 0;
    }
    Graphics::MaterialObject* obj = this->materialObject;
    if (obj != 0) {
        obj->ApplyMaterialDefaults();
    }
    Graphics::MaterialObject* result = this->materialObject;
    this->hasObject = false;
    this->materialObject = 0;
    return result;
}

#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace Graphics {

class MaterialArtParameter : public IMemoryFootprint {
public:
    MaterialArtParameter();
    virtual ~MaterialArtParameter() {}
    virtual int GetType() = 0;  // slot 2: ReturnZero/One/Five per subclass
    virtual void SetStage(unsigned short stage);
    virtual void SetSamplerName(void* name);
    virtual void SetDefault(void* textureName);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    void SetName(void* name);
    void* GetName();

    bool unk4;
    unsigned int nameId;
    bool valid;
};
}

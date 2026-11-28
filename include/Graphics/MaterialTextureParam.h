#pragma once

#include "ECBase/ECString.h"
#include "Graphics/MaterialParam.h"

namespace Graphics
{

class Texture;

class MaterialTextureParam : public MaterialParam
{
  public:
    MaterialTextureParam(unsigned short stage, const ECBase::ECString &name, const ECBase::PoolCharString &samplerName,
                         int usage);                          // 0x005105D0
    virtual ~MaterialTextureParam();                          // scalar deleting destructor 0x00510710
    virtual void GetMemoryFootprint(int *own, int *children); // 0x0050F870
    virtual unsigned short GetSamplerIndex();                 // 0x005105B0
    virtual void SetSamplerIndex(unsigned short index);       // 0x005105C0
    // The executable returns a PoolCharString. The current MaterialParam virtual
    // interface uses std::string.
    virtual std::string GetSamplerName() const; // 0x005106E0
    virtual bool Apply(void *vs, void *ps, void *unknown,
                       void *driver); // 0x0050F7E0
    virtual int vf18();               // 0x004137B0
    virtual void SetValue(const void *data, unsigned int bytes,
                          void *pass); // 0x0050F8F0

    static MaterialTextureParam *Create(const ECBase::ECString *name, const ECBase::PoolCharString *samplerName,
                                        unsigned short stage); // 0x00510660

  private:
    Texture *texture;            // +0x24
    unsigned short samplerIndex; // +0x28
    char pad2A[2];
    ECBase::PoolCharString samplerName; // +0x2C
};

inline MaterialTextureParam::~MaterialTextureParam()
{
}

} // namespace Graphics

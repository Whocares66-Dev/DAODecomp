#pragma once
namespace ECBase
{
class ECString;
}

namespace Graphics
{

class MaterialBuilderTemp
{
  public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp()
    {
    }
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t **attributes) = 0;
    virtual unsigned GetKind()
    {
        return kind;
    }
    void SetName(const ECBase::ECString &name);
    unsigned int kind;
};

} // namespace Graphics

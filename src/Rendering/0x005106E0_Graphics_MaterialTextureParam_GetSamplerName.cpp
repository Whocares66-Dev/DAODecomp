#include <string>
namespace Graphics
{
class MaterialTextureParam
{
  public:
    char pad0[0x2c];
    std::string unk2C;
    std::string GetSamplerName() const;
};
} // namespace Graphics
// FUNCTION: 0x005106E0
std::string Graphics::MaterialTextureParam::GetSamplerName() const
{
    return unk2C;
}

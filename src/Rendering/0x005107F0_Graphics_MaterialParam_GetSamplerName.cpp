#include <string>

namespace Graphics {

class MaterialParam {
public:
    std::string GetSamplerName() const;
};

}

// FUNCTION: 0x005107F0
std::string Graphics::MaterialParam::GetSamplerName() const
{
    return std::string("");
}

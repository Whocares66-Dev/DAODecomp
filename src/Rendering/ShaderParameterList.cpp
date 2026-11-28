#include "Renderer/ShaderParameterList.h"

typedef std::vector<Renderer::ShaderParameter> Parameters;
template <> Parameters::iterator Parameters::erase(iterator first, iterator last);
template <> void Parameters::resize(size_type count);
template <> void Parameters::_Tidy();

// FUNCTION: 0x0045A410
void Renderer::ShaderParameterList::Clear(bool releaseMemory)
{
    if (releaseMemory)
    {
        items.erase(items.begin(), items.end());
        std::vector<ShaderParameter>().swap(items);
    }
    else
    {
        if (!items.empty())
        {
            items.resize(0);
        }
    }
}

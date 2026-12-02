#include "Renderer/ShaderParameterList.h"

typedef std::vector<Renderer::ShaderParameter> Parameters;
// FUNCTION: 0x00459E20 std::vector<Renderer::ShaderParameter>::_Tidy
template __declspec(noinline) void Parameters::_Tidy();

// FUNCTION: 0x0045A410
void Renderer::ShaderParameterList::Clear(bool releaseMemory)
{
    if (releaseMemory)
    {
        erase(begin(), end());
        std::vector<ShaderParameter>().swap(*this);
    }
    else
    {
        if (!empty())
        {
            resize(0);
        }
    }
}

// FUNCTION: 0x0045A3B0
Renderer::ShaderParameterList::ShaderParameterList(unsigned int count)
{
    if (count > 0)
    {
        resize(count);
    }
}

// FUNCTION: 0x00459DB0 std::vector<Renderer::ShaderParameter>::erase

// FUNCTION: 0x00459E70 std::vector<Renderer::ShaderParameter>::~vector

// FUNCTION: 0x0045A2D0 std::vector<Renderer::ShaderParameter>::resize

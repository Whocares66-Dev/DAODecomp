#include "Renderer/ShaderParameter.h"
#include <vector>

// The vector<ShaderParameter> members ShaderParameterList.cpp and Renderer_Rest.cpp call out of line
// (declared there without a body).
typedef std::vector<Renderer::ShaderParameter> Parameters;

// FUNCTION: 0x00459DB0 std::vector<Renderer::ShaderParameter>::erase
template __declspec(noinline) Parameters::iterator Parameters::erase(Parameters::iterator first, Parameters::iterator last);

// FUNCTION: 0x00459E70 std::vector<Renderer::ShaderParameter>::~vector
template __declspec(noinline) Parameters::~vector();

// FUNCTION: 0x0045A2D0 std::vector<Renderer::ShaderParameter>::resize
template __declspec(noinline) void Parameters::resize(Parameters::size_type count);

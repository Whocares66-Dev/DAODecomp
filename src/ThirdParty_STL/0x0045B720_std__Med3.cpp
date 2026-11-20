// Candidate for 0x0045B720 std::_Med3<Graphics::IRenderable **,Renderer::TransformDistanceLess>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <algorithm>
#include <xmmintrin.h>

class Transformable {
public:
	virtual void vf00();
};

namespace Graphics {
class IRenderable : public Transformable {
};
}

namespace Renderer {
class TransformDistanceLess {
public:
	float x;
	float y;
	float z;
	bool operator()(Transformable* a, Transformable* b);
};
}

// FUNCTION: 0x0045B720 std::_Med3<Graphics::IRenderable **,Renderer::TransformDistanceLess>
template void std::_Med3<Graphics::IRenderable**, Renderer::TransformDistanceLess>(Graphics::IRenderable**, Graphics::IRenderable**, Graphics::IRenderable**, Renderer::TransformDistanceLess);

// Candidate for 0x0045B720 std::_Med3<Graphics::IRenderable **,Renderer::TransformDistanceLess>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <algorithm>
#include <xmmintrin.h>
#include "Renderer/TransformDistanceLess.h"  // verified class header (tools/adopt.py)



namespace Graphics {
class IRenderable : public Transformable {
};
}

namespace Renderer {

}

// FUNCTION: 0x0045B720 std::_Med3<Graphics::IRenderable **,Renderer::TransformDistanceLess>
template void std::_Med3<Graphics::IRenderable**, Renderer::TransformDistanceLess>(Graphics::IRenderable**, Graphics::IRenderable**, Graphics::IRenderable**, Renderer::TransformDistanceLess);

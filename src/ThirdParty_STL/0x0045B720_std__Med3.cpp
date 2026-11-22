// Candidate for 0x0045B720 std::_Med3<Graphics::IRenderable **,Renderer::TransformDistanceLess>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <xutility>
#include <xmmintrin.h>
#include "Renderer/TransformDistanceLess.h"  // verified class header (tools/adopt.py)
#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)

// The verified comparator accepts the transform interface pointer.
#undef _DEBUG_LT_PRED
#define _DEBUG_LT_PRED(pred, left, right) pred(reinterpret_cast<Transformable*>(left), reinterpret_cast<Transformable*>(right))
#include <algorithm>
#undef _DEBUG_LT_PRED



namespace Renderer {

}

// FUNCTION: 0x0045B720 std::_Med3<Graphics::IRenderable **,Renderer::TransformDistanceLess>
template void std::_Med3<Graphics::IRenderable**, Renderer::TransformDistanceLess>(Graphics::IRenderable**, Graphics::IRenderable**, Graphics::IRenderable**, Renderer::TransformDistanceLess);

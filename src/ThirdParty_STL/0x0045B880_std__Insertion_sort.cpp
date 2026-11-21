#include <algorithm>
#include "Renderer/TransformDistanceLess.h"  // verified class header (tools/adopt.py)

namespace Graphics { class IRenderable : public Transformable {}; }
namespace Renderer {

}
// FUNCTION: 0x0045B880 std::_Insertion_sort<Graphics::IRenderable **,Renderer::TransformDistanceLess>
template void std::_Insertion_sort(Graphics::IRenderable**, Graphics::IRenderable**, Renderer::TransformDistanceLess);

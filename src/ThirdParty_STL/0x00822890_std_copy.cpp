#include <algorithm>
namespace D3DDriver { class D3DUmbraRenderer { public: struct DebugLine { float values[12]; }; }; }
typedef D3DDriver::D3DUmbraRenderer::DebugLine Line;
namespace std { template<> Line* _Copy_opt<Line*, Line*, forward_iterator_tag>(Line*, Line*, Line*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag); }
// FUNCTION: 0x00822890 std::_Copy_opt
template Line* std::_Copy_opt<Line*, Line*>(Line*, Line*, Line*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

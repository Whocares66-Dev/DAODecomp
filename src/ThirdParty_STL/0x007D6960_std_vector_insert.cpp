#include <vector>
namespace EC { namespace Cutscene { class Actor { public: class ActionFrameBufferEffect { public: struct ParameterValue { int d[6]; bool operator==(const ParameterValue& o) const { return d[0] == o.d[0]; } bool operator<(const ParameterValue& o) const { return d[0] < o.d[0]; } }; }; }; } }
// FUNCTION: 0x007D6960 std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::insert
template class std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>;

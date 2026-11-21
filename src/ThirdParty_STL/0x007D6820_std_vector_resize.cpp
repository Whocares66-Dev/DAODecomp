#include <vector>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect {
struct ParameterValue { char data[24]; bool operator==(const ParameterValue& x) const { return data[0] == x.data[0]; } bool operator<(const ParameterValue& x) const { return data[0] < x.data[0]; } };
} } } }
// FUNCTION: 0x007D6820 std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::resize
template class std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>;

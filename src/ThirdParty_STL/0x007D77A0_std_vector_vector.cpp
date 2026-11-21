#include <vector>
namespace EC { namespace Cutscene { class Actor { public: class ActionFrameBufferEffect { public: struct ParameterValue { int unk0, unk4, unk8, unkC, unk10, unk14; }; }; }; } }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: ECDynArray(unsigned int n);
};
}
// FUNCTION: 0x007D77A0
ECBase::ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::ECDynArray(unsigned int n) {
    if (n > 0) resize(n);
}

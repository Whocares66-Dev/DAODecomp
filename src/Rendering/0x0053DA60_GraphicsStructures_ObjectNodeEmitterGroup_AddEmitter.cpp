// best attempt, score 4 (0 = match), Claude Haiku 5.5: score 4: 0 bytes differ. Code: AddEmitter(unsigned int) calls emitters.VectorIndexOf(emitterNode) == -1 then emitters.push_back(emitterNode), with emitters at +0x240 and std::vector<unsigned int> stand-in. Only remaining issue is NAME: 0x0063C4B0 library name Core::VectorIndexOf<unsigned int> is a thiscall on the vector (ecx = vector), so it cannot be a free Core:: function without changing the ABI, and I did not fake a class named Core. Suspect the library name should be a member of std::vector (e.g. std::vector<>::VectorIndexOf) or the library's Core:: qualifier is wrong. NAME: 0x0063C4B0 Core::VectorIndexOf<unsigned int> cannot be right as a free-function name because the call is thiscall with ecx = the vector.
namespace std {
template<class T> struct vector {
    void push_back(const T& v);
    int VectorIndexOf(const T& value);
};
}

namespace GraphicsStructures {
class ObjectNodeEmitterGroup {
public:
    char pad0[0x240];
    std::vector<unsigned int> emitters;
    void AddEmitter(unsigned int emitterNode);
};
}

// FUNCTION: 0x0053DA60
void GraphicsStructures::ObjectNodeEmitterGroup::AddEmitter(unsigned int emitterNode)
{
    if (emitters.VectorIndexOf(emitterNode) == -1) {
        emitters.push_back(emitterNode);
    }
}

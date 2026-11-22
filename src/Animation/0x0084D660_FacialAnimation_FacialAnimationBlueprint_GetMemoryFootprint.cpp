#include <list>
#include "Graphics/IMemoryFootprint.h"


template<class V> class StringMap {
public:
    typedef std::list<std::pair<const std::wstring, V> > List;
    typedef std::pair<typename List::iterator, bool> Position;

    int pred;
    List nodes;
    int pad10[6];
    std::wstring defaultName;
    V defaultValue;

    __forceinline Position FirstPosition() {
        Position pos;
        if (!nodes.empty()) {
            pos.first = nodes.begin();
            pos.second = true;
        }
        return pos;
    }
    __forceinline const std::wstring& GetKey(const Position& pos) {
        return pos.second ? pos.first->first : defaultName;
    }
    __forceinline void Next(Position& pos) {
        if (pos.second) {
            ++pos.first;
            if (!(pos.first != nodes.end())) pos.second = false;
        }
    }
};

namespace OC3Ent { namespace Face { class FxActor; } }
namespace FacialAnimation {
class IFacialAnimationBlueprint {};
class FacialAnimationBlueprint : public Graphics::IMemoryFootprint, public IFacialAnimationBlueprint {
public:
    virtual void GetMemoryFootprint(int* bytes, int* other);
    OC3Ent::Face::FxActor* actor;
    StringMap<int> boneIndices;
};
}

// FUNCTION: 0x0084D660
void FacialAnimation::FacialAnimationBlueprint::GetMemoryFootprint(int* bytes, int* other)
{
    *bytes += sizeof(*this);
    StringMap<int>::Position pos = boneIndices.FirstPosition();
    while (pos.second) {
        *bytes += boneIndices.GetKey(pos).length() * sizeof(wchar_t) + sizeof(int);
        boneIndices.Next(pos);
    }
}


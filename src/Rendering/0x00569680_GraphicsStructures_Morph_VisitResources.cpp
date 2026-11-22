#include "ECBase/ECString.h"
#include "Graphics/IMemoryFootprint.h"
#include <list>

// The pointer-list header declares its own four-word vector layout.
#define vector MorphPointerListVector
#include "Multithreading/SynchSafePointerList.h"
#undef vector

template<class V>
class StringMap {
public:
    typedef std::list<std::pair<const ECBase::ECString, V> > List;
    typedef std::pair<typename List::iterator, bool> Position;

    __forceinline Position FirstPosition() {
        Position pos;
        if (!nodes.empty()) {
            pos.first = nodes.begin();
            pos.second = true;
        }
        return pos;
    }

    __forceinline V& GetValueOrDefault(const Position& pos) {
        if (pos.second)
            return pos.first->second;
        return defaultValue;
    }

    __forceinline void Next(Position& pos) {
        if (pos.second) {
            ++pos.first;
            if (!(pos.first != nodes.end()))
                pos.second = false;
        }
    }

    int pred;
    List nodes;
    int pad10[6];
    ECBase::ECString defaultName;
    V defaultValue;
};

namespace GraphicsStructures {
class Morph : public virtual Multithreading::SynchSafePointerList<Morph> {
public:
    class NodeInfo : public Graphics::IMemoryFootprint {
    public:
        virtual ~NodeInfo();
        virtual void GetMemoryFootprint(int*, int*);
        void VisitResources(void* visitor);
        int pad[8];
    };

    virtual ~Morph();
    virtual void GetMemoryFootprint(int*, int*);
    void VisitResources(void* visitor);

    std::wstring name;
    StringMap<NodeInfo> info;
};
}

// FUNCTION: 0x00569680
void GraphicsStructures::Morph::VisitResources(void* visitor)
{
    StringMap<NodeInfo>::Position pos = info.FirstPosition();
    while (pos.second) {
        info.GetValueOrDefault(pos).VisitResources(visitor);
        info.Next(pos);
    }
}

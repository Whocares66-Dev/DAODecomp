#include "ECBase/ECString.h"
#include <vector>

namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    ECDynArray(unsigned int count);
    // The executable keeps vector cleanup out of line.
    __declspec(noinline) ~ECDynArray() throw() {}
    void DeleteAll(bool deleteElements);
    void push_back(const T& value);
    static T s_default;
    using std::vector<void*>::_Myfirst;
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    virtual ~FrameBufferFilter();
    bool enabled;
    void Refresh();
};

// The stage uses the pool string family, independently of the legacy header.
class FrameBufferStage {
public:
    virtual ~FrameBufferStage();
    FrameBufferStage(const ECBase::ECString& name, int event);
    void Refresh();
    void AddFilter(unsigned int filter);
    ECBase::ECString name;
    int event;
    bool filtersDirty;
    ECBase::ECDynArray<unsigned int> filterIds;
};
}

// From src/Rendering/0x00454470_Renderer_FrameBufferStage_FrameBufferStage.cpp
// FUNCTION: 0x00454470
Renderer::FrameBufferStage::FrameBufferStage(const ECBase::ECString& n, int e)
    : event(e), filtersDirty(false), filterIds(0)
{
    name = n;
}

// From src/Rendering/0x0045F6E0_Renderer_FrameBufferStage_Refresh.cpp

// FUNCTION: 0x0045F6E0
void Renderer::FrameBufferStage::Refresh() {
    for (unsigned int i = 0; i < filterIds.size(); ++i) {
        FrameBufferFilter* const* p = (i < filterIds.size()) ? reinterpret_cast<FrameBufferFilter* const*>(&filterIds._Myfirst[i]) : &ECBase::ECDynArray<FrameBufferFilter*>::s_default;
        (*p)->Refresh();
    }
}

// From src/Rendering/0x00460390_Renderer_FrameBufferStage_FrameBufferStage.cpp
#define items filterIds
// FUNCTION: 0x00460390
Renderer::FrameBufferStage::~FrameBufferStage()
{
    ((ECBase::ECDynArray<void*>*)&items)->DeleteAll(true);
}

// From src/Rendering/0x00460400_Renderer_FrameBufferStage_AddFilter.cpp
// FUNCTION: 0x00460400
void Renderer::FrameBufferStage::AddFilter(unsigned int filter)
{
    if (filter != 0 && reinterpret_cast<FrameBufferFilter*>(filter)->enabled) {
        filterIds.push_back(filter);
        filtersDirty = true;
    }
}


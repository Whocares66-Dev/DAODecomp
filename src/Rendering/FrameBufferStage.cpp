#include "../../include/Renderer/FrameBufferStage.h"

namespace Renderer {
class FrameBufferFilter {
public:
    void Refresh();
};
}

namespace Renderer {
struct FilterVector {
    int pad0;
    FrameBufferFilter** first;
    FrameBufferFilter** last;

    unsigned int size() const {
        if (first == 0) {
            return 0;
        }
        return (unsigned int)(last - first);
    }
};
}

namespace ECBase {
template <class T>
struct ECDynArray {
    void DeleteAll(bool deleteElements);
};
}

// From src/Rendering/0x00454470_Renderer_FrameBufferStage_FrameBufferStage.cpp
// FUNCTION: 0x00454470
Renderer::FrameBufferStage::FrameBufferStage(const std::wstring& n, int e)
    : event(e), filtersDirty(false)
{
    name = n;
}

// From src/Rendering/0x0045F6E0_Renderer_FrameBufferStage_Refresh.cpp
#define filters filterIds
// FUNCTION: 0x0045F6E0
void Renderer::FrameBufferStage::Refresh() {
    for (unsigned int i = 0; i < filters.size(); ++i) {
        FrameBufferFilter** p = (i < filters.size()) ? &filters.first[i] : &std::vector<FrameBufferFilter*>::s_default;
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
    if (filter != 0 && *((char*)filter + 4) != 0) {
        filterIds.push_back(filter);
        filtersDirty = true;
    }
}


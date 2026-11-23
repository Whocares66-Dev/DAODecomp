#include "Renderer/FrameBufferFilter.h"

// The stage header also declares its own STL types. Keep those declarations
// separate while binding the stage members to the filter header's std types.
namespace Renderer { namespace StageHeaderStd = ::FrameBufferFilterSupport; }
#define vector FrameBufferFilterVector
#define std StageHeaderStd
#include "../../include/Renderer/FrameBufferStage.h"
#undef std
#undef vector
namespace ECBase {
template <class T>
struct ECDynArray {
    void DeleteAll(bool deleteElements);
};
}

// From src/Rendering/0x00454470_Renderer_FrameBufferStage_FrameBufferStage.cpp
// FUNCTION: 0x00454470
Renderer::FrameBufferStage::FrameBufferStage(const std::wstring& n, int e)
    : event(e), filtersDirty(false), filterIds(0)
{
    name = n;
}

// From src/Rendering/0x0045F6E0_Renderer_FrameBufferStage_Refresh.cpp

// FUNCTION: 0x0045F6E0
void Renderer::FrameBufferStage::Refresh() {
    for (unsigned int i = 0; i < filterIds.size(); ++i) {
        FrameBufferFilter* const* p = (i < filterIds.size()) ? reinterpret_cast<FrameBufferFilter* const*>(&filterIds._Myfirst[i]) : &FrameBufferFilterSupport::FrameBufferFilterVector<FrameBufferFilter*>::s_default;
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


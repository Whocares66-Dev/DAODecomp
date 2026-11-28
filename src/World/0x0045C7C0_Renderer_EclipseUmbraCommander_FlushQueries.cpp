#include "Renderer/EclipseUmbraCommander.h"
#include "Eclipse/IGraphics.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Renderer/SubmissionQueue.h"
#include "Renderer/TransformDistanceLess.h"
#include "Renderer/NodePositionDistanceLess.h"
#include "Math/Vector4f.h"

template <> bool std::vector<unsigned int>::empty() const;
template <> void ECBase::ECDynArray<unsigned int>::Clear(bool release);

namespace Renderer
{
extern SubmissionQueue *g_umbraSubmissionQueue;
}

extern Eclipse::IGraphics *g_graphics;
extern int g_viewState;

// FUNCTION: 0x0045C7C0
void Renderer::EclipseUmbraCommander::FlushQueries()
{
    if (flag != 0)
    {
        g_pUmbraRenderer->EndBatch();
        flag = 0;
    }
    if (v1.empty() && v3.empty())
    {
        return;
    }
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    void *node = scene->GetCamera();
    Graphics::ICamera *cam = (Graphics::ICamera *)::Renderer::ResolveCamera(node);
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    cam->GetPosition(&pos.x);
    v1.Sort(::Renderer::TransformDistanceLess(pos));
    v3.Sort(::Renderer::NodePositionDistanceLess(pos));
    ::Renderer::g_umbraSubmissionQueue->Clear();
    ::Renderer::g_umbraSubmissionQueue->AddAll(&v1);
    ::Renderer::g_umbraSubmissionQueue->AddAll(&v3);
    ::Renderer::g_umbraSubmissionQueue->Render(&g_viewState);
    v1.Clear(false);
    v3.Clear(false);
}

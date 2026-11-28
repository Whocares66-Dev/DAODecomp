#include "ECBase/ECString.h"
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBIBindTarget.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FBRenderTargetResource.h"

// Local declarations avoid the legacy headers' incompatible string and vector
// stand-ins. These call sites construct ECString temporaries through 0x004C2480
// and destroy them through 0x004C0DB0; retain the out-of-line engine string
// operations.
namespace Renderer
{
class FrameBufferStage
{
  public:
    virtual ~FrameBufferStage();
    FrameBufferStage(const ECBase::ECString &, int);
    void AddFilter(unsigned);
    ECBase::ECString name;
    int event;
    bool filtersDirty;
    int filterIds[4];
};
class FrameBufferFilter
{
  public:
    virtual ~FrameBufferFilter();
    FrameBufferFilter(const ECBase::ECString &, const ECBase::ECString &);
    void *SetTextureParameter(const ECBase::ECString &, void *);
    void AddInstruction(void *);
    void *FindSemantic(wchar_t *);
    bool enabled4;
    char pad5[3];
    ECBase::ECString name;
    int instructions[4];
    void *material;
};
class FBIAssignFloat32 : public FrameBufferInstruction
{
  public:
    virtual void Execute();
    FBIAssignFloat32(FrameBufferFilter *, const wchar_t *, float);
    float *target;
    float value;
};
} // namespace Renderer

#pragma auto_inline(on)
namespace Renderer
{
class FrameBufferEffect
{
  public:
    void AddResource(void *);
    void AddStage(unsigned);
};
void *__cdecl CreateFrameBufferResource(const wchar_t *, int);
namespace ShadowMaps
{
struct Partition
{
    char pad[0x6a0];
    FBRenderTargetResource *resource;
    int pad6a4;
    FrameBufferStage *stage;
    char pad6ac[0x18];
    FBIAssignFloat32 *horizontal;
    FBIAssignFloat32 *vertical;
    int pad6cc;
};
struct PartitionDescription
{
    float range;
    unsigned mapSize;
    int format;
};
extern Partition *s_partitions;
extern unsigned s_partitionCount;
extern FrameBufferEffect *s_effect;
extern FBRenderTargetResource *s_temporaryTarget;
extern int s_mapSize, s_mapFormat;
extern PartitionDescription *s_partitionDescriptions;
void CreateBlurFilters();
} // namespace ShadowMaps
} // namespace Renderer
// FUNCTION: 0x00454510
void Renderer::ShadowMaps::CreateBlurFilters()
{
    static float s_initialBlurWidth = 0.35f;
    if (s_partitions && s_effect && !s_temporaryTarget)
    {
        s_temporaryTarget = (FBRenderTargetResource *)CreateFrameBufferResource(L"ISMTemporaryTarget", 0);
        s_temporaryTarget->unk2C = s_mapSize;
        s_temporaryTarget->unk30 = s_mapSize;
        s_temporaryTarget->SetFormat(s_mapFormat);
        if (s_temporaryTarget->Create())
        {
            s_effect->AddResource(s_temporaryTarget);
            for (unsigned i = 0; i < s_partitionCount; ++i)
            {

                s_partitions[i].stage = new FrameBufferStage(L"Filtering stage", 11);
                FrameBufferFilter *h = new FrameBufferFilter(L"Horizontal filter", L"GaussianBlur");
                FrameBufferFilter *v = new FrameBufferFilter(L"Vertical filter", L"GaussianBlur");
                if (!h->enabled4 || !v->enabled4)
                {
                    delete h;
                    delete v;
                    delete s_partitions[i].stage;
                    s_partitions[i].stage = 0;
                }
                else
                {
                    s_partitions[i].horizontal = new FBIAssignFloat32(h, L"fBlurWidth", s_initialBlurWidth);
                    s_partitions[i].vertical = new FBIAssignFloat32(v, L"fBlurWidth", s_initialBlurWidth);
                    h->SetTextureParameter((const wchar_t *)L"Decal0", &s_partitions[i].resource->sync58);
                    h->AddInstruction(s_partitions[i].horizontal);
                    h->AddInstruction(
                        new FBIAssignFloat32(h, L"fWindowWidth", (float)s_partitionDescriptions[i].mapSize));
                    h->AddInstruction(new FBIBindTarget((RenderTarget *)s_temporaryTarget, 0, 0));
                    h->AddInstruction(new FBIRunSemantic(h, h->FindSemantic(L"HBlurShadow"), s_temporaryTarget));
                    v->SetTextureParameter((const wchar_t *)L"Decal0", &s_temporaryTarget->sync58);
                    v->AddInstruction(s_partitions[i].vertical);
                    v->AddInstruction(
                        new FBIAssignFloat32(v, L"fWindowHeight", (float)s_partitionDescriptions[i].mapSize));
                    v->AddInstruction(new FBIBindTarget((RenderTarget *)s_partitions[i].resource, 0, 0));
                    v->AddInstruction(new FBIRunSemantic(v, v->FindSemantic(L"VBlurShadow"), s_partitions[i].resource));
                    s_partitions[i].stage->AddFilter((unsigned)h);
                    s_partitions[i].stage->AddFilter((unsigned)v);
                    s_effect->AddStage((unsigned)s_partitions[i].stage);
                }
            }
        }
    }
}

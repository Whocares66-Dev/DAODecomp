#include <windows.h>
#include "Graphics/ISceneInstance.h" // verified class header (tools/adopt.py)

namespace Graphics
{
class Caps
{
  public:
    int pad0[5];
    unsigned char flag14;
};

class Driver
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39(int a, int b);
    virtual void slot40();
    virtual void slot41();
    virtual Caps *slot42();
};

class LightManagerDefault
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void BeginUpdate(void *scene, void *camera);
    void ChooseLightsOf(int *light);
};

class GraphicsDriver
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual ISceneInstance *slot9();
};

Driver *__cdecl GetCurrentDriver();
} // namespace Graphics

class ViewObj
{
  public:
    virtual void vf00();
    virtual void vf04(void *a);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10(void *a);
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual ViewObj *vf64(int a);
};

class UmbraRenderer
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
};

class VisibleObjectRange
{
  public:
    void GetVectorRange(int ***begin, int ***end);
};

extern int g_multisampleRequest;
extern int g_multisampleLimit;
extern bool g_umbraDrawDisabled;
extern UmbraRenderer *g_pUmbraRenderer;
extern int g_viewState[];
extern Graphics::GraphicsDriver *g_graphics;

namespace Renderer
{
class Renderer
{
  public:
    int pad0[0x20 / 4];
    VisibleObjectRange coreAt20;

    class ShadowMaps
    {
      public:
        static bool IsEnabled();
        static void CollectCasters(void *p);
    };

    static void *ResolveCamera(void *node);
    void DrawVisible();
};

} // namespace Renderer

// FUNCTION: 0x0045BDB0
void Renderer::Renderer::DrawVisible()
{
    if (!g_umbraDrawDisabled)
    {
        int **begin;
        int **end;
        Graphics::Driver *driver = Graphics::GetCurrentDriver();
        unsigned m = g_multisampleLimit;
        if ((unsigned)g_multisampleLimit >= (unsigned)g_multisampleRequest)
            m = g_multisampleRequest;
        if (m > 0 || driver->slot42()->flag14 != 0)
            driver->slot39(0x1e, 1);
        Graphics::ISceneInstance *scene = g_graphics->slot9();
        void *camera = ResolveCamera(scene->GetCamera());
        Graphics::LightManagerDefault *mgr = static_cast<Graphics::LightManagerDefault *>(scene->GetManager(1));
        mgr->BeginUpdate(scene, camera);
        coreAt20.GetVectorRange(&begin, &end);
        int **cur = begin;
        if (cur < end)
        {
            do
            {
                mgr->ChooseLightsOf((int *)*cur);
                ++cur;
            } while (cur < end);
        }
        if (ShadowMaps::IsEnabled())
            ShadowMaps::CollectCasters(&coreAt20);
        ViewObj *ctx = ((ViewObj *)camera)->vf64(0);
        ctx->vf14();
        ctx->vf04(&coreAt20);
        ctx->vf10(g_viewState);
        g_pUmbraRenderer->vf2C();
        driver->slot39(0x1e, 0);
    }
}

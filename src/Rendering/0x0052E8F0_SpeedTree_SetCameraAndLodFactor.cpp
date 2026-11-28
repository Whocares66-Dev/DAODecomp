// Candidate for 0x0052E8F0 SpeedTree::SetCameraAndLodFactor.
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h" // verified class header (tools/adopt.py)
#include "CClientExoApp.h"

__declspec(align(16)) struct Vector4
{
    float x, y, z, w;
};

struct Scratch56
{
    Vector4 a;
    Vector4 b;
    Vector4 c;
    int d;
    int e;
};

class CSpeedTreeRT
{
  public:
    static void __cdecl SetCamera(float *pos, float *dir);
};

class GraphicsDevice
{
  public:
    virtual void s00();
    virtual void s04();
    virtual void s08();
    virtual void s0c();
    virtual void s10();
    virtual void s14();
    virtual void s18();
    virtual void s1c();
    virtual void s20();
    virtual void s24();
    virtual void s28();
    virtual void s2c();
    virtual void s30();
    virtual void s34();
    virtual void s38();
    virtual void s3c();
    virtual void s40();
    virtual void s44();
    virtual void s48();
    virtual void s4c();
    virtual void s50();
    virtual void s54();
    virtual void s58();
    virtual void s5c();
    virtual void s60();
    virtual void s64();
    virtual void s68();
    virtual void s6c();
    virtual void s70();
    virtual void s74();
    virtual void s78();
    virtual void s7c();
    virtual void s80();
    virtual void s84();
    virtual void s88();
    virtual void s8c();
    virtual void s90();
    virtual void s94();
    virtual void s98();
    virtual void s9c();
    virtual void sa0();
    virtual void sa4();
    virtual void sa8();
    virtual void sac();
    virtual void sb0();
    virtual void sb4();
    virtual void sb8();
    virtual void sbc();
    virtual void sc0();
    virtual void sc4();
    virtual void sc8();
    virtual void scc();
    virtual void sd0();
    virtual void sd4();
    virtual void sd8();
    virtual void sdc();
    virtual void se0();
    virtual void se4();
    virtual void se8();
    virtual void sec();
    virtual void sf0();
    virtual void sf4();
    virtual bool query();
};

namespace GraphicsStructures
{
class SpeedTreeModel
{
  public:
    static int s_instanceCount;
};
} // namespace GraphicsStructures

class SpeedTree
{
  public:
    virtual void s00();
    virtual void s04();
    virtual void s08();
    virtual void s0c();
    virtual void s10();
    virtual void s14();
    virtual void s18();
    virtual void s1c();
    virtual void s20();
    virtual void s24();
    virtual void s28();
    virtual void s2c();
    virtual void s30();
    virtual void s34();
    virtual void vf38(Vector3 *pos);
    virtual void s3c();
    virtual void s40();
    virtual void s44();
    virtual void s48();
    virtual void s4c();
    virtual void s50();
    virtual void s54();
    virtual void s58();
    virtual void s5c();
    virtual void s60();
    virtual void s64();
    virtual int vf68();
    virtual void s6c();
    virtual void s70();
    virtual void s74();
    virtual void s78();
    virtual void s7c();
    virtual void s80();
    virtual float vf84();
    virtual void s88();
    virtual void *vf8c(void *out);

    static void SetCameraAndLodFactor(SpeedTree *camera);
    static void __cdecl UpdateCameraAngles();
    static float s_lodFactorSquared;
    SpeedTree *unk4;
};

extern Vector3 g_speedTreeCameraPosition;
extern SpeedTree *g_speedTreeCamera;
extern unsigned char g_captureMovie;
extern GraphicsDevice *g_graphics;
extern float g_treeLodFactor;
extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x0052E8F0
void SpeedTree::SetCameraAndLodFactor(SpeedTree *camera)
{
    struct
    {
        Vector4 row0, row1, row2, row3;
    } matrixStorage;
    Math::Matrix4x4f &matrix = *(Math::Matrix4x4f *)&matrixStorage;
    Scratch56 buf;
    if (camera->vf68() != 3)
    {
        camera->vf38(&g_speedTreeCameraPosition);
        SpeedTree *piVar5 = 0;
        if (camera->vf68() == 0 || camera->vf68() == 1)
        {
            piVar5 = camera;
            void *p = camera->vf8c(&buf);
            *(__m128 *)&matrix.row2 = *(__m128 *)((char *)p + 0x20);
            g_speedTreeCamera = camera;
        }
        else
        {
            if (camera->vf68() == 2)
            {
                piVar5 = camera->unk4;
                if (piVar5 == 0)
                {
                    return;
                }
                void *p = piVar5->vf8c(&buf);
                matrix = *(Math::Matrix4x4f *)p;
                g_speedTreeCamera = piVar5;
            }
        }
        if (!g_captureMovie && piVar5 != 0)
        {
            char cVar3 = g_graphics->query();
            if (cVar3 != 0)
            {
                float lod = g_treeLodFactor;
                int mode = g_clientExoApp->GetGameMode();
                if (mode == 0 || mode == 1)
                {
                    s_lodFactorSquared = lod * lod;
                }
                else
                {
                    float t = (float)(piVar5->vf84() / 1.0471967458724976);
                    double r = 1.0 / t;
                    if (3.0 < r)
                    {
                        r = 3.0;
                    }
                    float f1 = (float)r;
                    float m = f1 * lod;
                    s_lodFactorSquared = m * m;
                }
            }
            else
            {
                s_lodFactorSquared = 1.0f;
            }
        }
        if (GraphicsStructures::SpeedTreeModel::s_instanceCount > 0)
        {
            Vector3 dir;
            dir.x = matrix.row2.x;
            dir.y = matrix.row2.y;
            dir.z = matrix.row2.z;
            CSpeedTreeRT::SetCamera((float *)&g_speedTreeCameraPosition, (float *)&dir);
        }
        SpeedTree::UpdateCameraAngles();
    }
}

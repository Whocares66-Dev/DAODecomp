#include <math.h>
#include <string.h>
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
template <class T> class vector
{
  public:
    int unk0;
    T *begin;
    T *end;
    T *cap;
    unsigned size() const
    {
        return begin == 0 ? 0 : (unsigned)(end - begin);
    }
    T &operator[](unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return begin[i];
    }
};
} // namespace std
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    static T s_default;
    T &At(unsigned i)
    {
        if (i < size())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
} // namespace ECBase
class CSpeedWind
{
  public:
    int unk0;
    void Advance(float, bool, bool, float, float, float);
    int GetNumWindMatrices();
    float *GetWindMatrix(int);
    int GetNumLeafAngleMatrices();
    void GetRockAngles(float *);
    void GetRustleAngles(float *);
    float GetFinalStrength();
};
class CSpeedTreeRT
{
  public:
    static void GetCamera(float *, float *);
};
class SpeedTree
{
  public:
    int unk0;
    CSpeedWind winds[5];
    int unk18;
    float time;
    ECBase::ECDynArray<Math::VectorUA4f> matrices[5];
    ECBase::ECDynArray<float> rustle[5];
    ECBase::ECDynArray<float> rock[5];
    ECBase::ECDynArray<Math::VectorUA4f> angles[5];
    float swayTime[5];
    Math::VectorUA4f sway[5];
    ECBase::ECDynArray<float> offsets;
    void UpdateWinds(float dt);
};

// FUNCTION: 0x0052ED90
void SpeedTree::UpdateWinds(float dt)
{
    static bool s_windsEnabled = true;
    if (!s_windsEnabled)
        return;
    time += dt;
    for (unsigned i = 0; i < 5; i++)
    {
        CSpeedWind *wind = &winds[i];
        struct V3
        {
            float x, y, z;
        };
        V3 camera, direction;
        CSpeedTreeRT::GetCamera(&camera.x, &direction.x);
        float *windOffset = &offsets.At(i);
        wind->Advance(*windOffset + time, true, false, direction.x, direction.y, direction.z);
        int n = wind->GetNumWindMatrices();
        for (int j = 0; j < n; j++)
        {
            __declspec(align(16)) struct
            {
                int raw[16];
            } storage;
            Math::Matrix4x4f *m = (Math::Matrix4x4f *)storage.raw;
            *m = wind->GetWindMatrix(j);
            matrices[i].At(j * 4).Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f((const void *)&m->row0));
            matrices[i].At(j * 4 + 1).Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f((const void *)&m->row1));
            matrices[i].At(j * 4 + 2).Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f((const void *)&m->row2));
            const void *row3 = &m->row3;
            matrices[i].At(j * 4 + 3).Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(row3));
        }
        for (unsigned j = n; j < 7; j++)
        {
            matrices[i].At(j * 4).Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(1, 0, 0, 0));
            matrices[i].At(j * 4 + 1).Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0, 1, 0, 0));
            matrices[i].At(j * 4 + 2).Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0, 0, 1, 0));
            matrices[i].At(j * 4 + 3).Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0, 0, 0, 1));
        }
        wind->GetNumLeafAngleMatrices();
        wind->GetRockAngles(&rock[i].At(0));
        wind->GetRustleAngles(&rustle[i].At(0));
        int count;
        count = wind->GetNumLeafAngleMatrices();
        for (int j = count; j < 20; j++)
        {
            rustle[i].At(j) = 0.0;
            rock[i].At(j) = 0.0;
        }
        swayTime[i] += (float)pow(wind->GetFinalStrength(), 1.0f) * 40.0 * dt;
        float t = swayTime[i];
        sway[i].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(
            cos((float)(t * 0.05000000074505806)) * (sin((float)(t * 0.07500000298023224)) * 0.001500000013038516),
            cos((float)(t * 0.10000000149011612)) * 0.001500000013038516, 0, 0));
        count = wind->GetNumLeafAngleMatrices();
        float *out = (float *)&angles[i].At(0);
        for (int j = 0; j < count; j++)
        {
            *out++ = rock[i].At(j) * 0.017453279346227646;
            *out = rustle[i].At(j) * 0.017453279346227646;
            out += 3;
        }
        memset(out, 0, 0x50 - count);
    }
}

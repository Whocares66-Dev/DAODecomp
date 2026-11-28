#include "GraphicsStructures/EmitterFlipbook.h" // verified class header (tools/adopt.py)
namespace std
{
class wstring
{
  public:
    int pad[7];
    wstring();
    ~wstring();
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int pad[4];
    ECDynArray(unsigned int count);
};
} // namespace ECBase

struct Vector4
{
    float x, y, z, w;
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
    {
    }
    void Set(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

namespace Stub
{
class Vector4One
{
  public:
    static Vector4 s_vector;
    static int s_guard;
};
void NoOp();
} // namespace Stub

int __cdecl atexit(void(__cdecl *func)(void));

namespace GraphicsStructures
{
class EmitterSplatParameters
{
  public:
    int unk00;
    float unk04;
    float unk08;
    int unk0c;
    int unk10;
    float unk14;
    float unk18;
    EmitterFlipbook flip;            // 0x1c
    std::wstring name;               // 0x28
    ECBase::ECDynArray<void *> list; // 0x44
    Vector4 unk54;                   // 0x54
    EmitterSplatParameters();
};
} // namespace GraphicsStructures

// FUNCTION: 0x00541AE0
GraphicsStructures::EmitterSplatParameters::EmitterSplatParameters() : list(0)
{
    unk04 = 0.0f;
    unk0c = 0;
    unk08 = 0.0f;
    unk10 = 0;
    unk14 = 0.0f;
    unk18 = 0.0f;
    if ((Stub::Vector4One::s_guard & 1) == 0)
    {
        Stub::Vector4One::s_guard |= 1;
        Stub::Vector4One::s_vector.Set(1.0f, 1.0f, 1.0f, 1.0f);
        atexit(Stub::NoOp);
    }
    unk54 = Stub::Vector4One::s_vector;
}

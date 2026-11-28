#include "Math/Vector4f.h"
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)
#include "Stub.h"
namespace std
{
class wstring
{
  public:
    int pad[7];
    wstring();
    ~wstring();
};
template <class T> class vector
{
  public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy();
    ~vector()
    {
        _Tidy();
    }
};
template <> class vector<void *>
{
  public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    ECDynArray(unsigned int count);
    void DeleteAll(bool deleteElements);
};
} // namespace ECBase

namespace Multithreading
{
template <class T> class SynchSafePointer
{
  public:
    char v;
    SynchSafePointer(void *object);
    void *operator=(void *object);
    void Release();
    ~SynchSafePointer()
    {
        Release();
    }
};
} // namespace Multithreading

namespace General
{
class SafePointer
{
  public:
    int pad[2];
    SafePointer(void *object);
    void *Assign(void *target);
    void Release();
    ~SafePointer()
    {
        Release();
    }
};
} // namespace General

namespace std
{
template <class A, class B> struct pair
{
    A first;
    B second;
    pair();
    void cleanup();
    ~pair()
    {
        cleanup();
    }
};
} // namespace std

namespace Graphics
{

class MaterialPass : public Graphics::IMemoryFootprint
{
  public:
    MaterialPass();
    virtual void Load();
    virtual void Apply();
    virtual void Validate();
    virtual void Rebind();
    virtual void ApplyParameter();
    virtual void vf1C();
    virtual ~MaterialPass();
    virtual void GetMemoryFootprint(int *a, int *b);

    std::wstring field4;
    std::wstring field20;
    Multithreading::SynchSafePointer<int> field3C;
    char pad3D[7];
    Multithreading::SynchSafePointer<int> field44;
    char pad45[7];
    unsigned int unk4C;
    unsigned int unk50;
    General::SafePointer field54;
    General::SafePointer field5C;
    bool field_0x64;
    char pad65[3];
    ECBase::ECDynArray<void *> field68;
    ECBase::ECDynArray<void *> field78;
    ECBase::ECDynArray<void *> field88;
    ECBase::ECDynArray<void *> field98;
    std::vector<void *> fieldA8;
    std::vector<void *> fieldB8;
    std::vector<void *> fieldC8;
    int padD8[2];
    std::pair<int, bool> fieldE0;
    char padE4[0x4];
    unsigned int unkEC;
    unsigned int unkF0;
    ECBase::ECDynArray<Math::Vector4f> fieldF4;
    ECBase::ECDynArray<Math::Vector4f> field104;
};
} // namespace Graphics

// FUNCTION: 0x00505F20
Graphics::MaterialPass::MaterialPass()
    : field3C(0), field44(0), field54(0), field5C(0), field68(0), field78(0), field88(0), field98(0), fieldA8(0),
      fieldB8(0), fieldC8(0), fieldE0(), unkF0(0), fieldF4(0), field104(0)
{
    field3C = 0;
    field44 = 0;
    field54.Assign(0);
    unk4C = 0;
    unk50 = 0;
    unkEC = 0;
    field_0x64 = true;
}

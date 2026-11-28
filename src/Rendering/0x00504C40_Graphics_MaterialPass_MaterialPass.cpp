#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)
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
    void DeleteAll(bool deleteElements);
};
} // namespace ECBase

namespace Multithreading
{
template <class T> class SynchSafePointer
{
  public:
    char v;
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
    void Release();
    ~SafePointer()
    {
        Release();
    }
};
} // namespace General

class Stub
{
  public:
    int x;
    void NoOp();
    ~Stub()
    {
        NoOp();
    }
};

namespace Graphics
{

class MaterialPass : public Graphics::IMemoryFootprint
{
  public:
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
    char pad4C[8];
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
    Stub fieldE0;
    char padE4[0x10];
    std::vector<void *> fieldF4;
    std::vector<void *> field104;
};
} // namespace Graphics

// FUNCTION: 0x00504C40
Graphics::MaterialPass::~MaterialPass()
{
    field68.DeleteAll(false);
    field78.DeleteAll(false);
    field88.DeleteAll(false);
    field98.DeleteAll(false);
}

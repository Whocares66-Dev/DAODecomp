#include <windows.h>

namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};

template <class T> struct vector
{
    int pad[4];
    void _Tidy();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std

namespace GraphicsStructures
{

class ClothAttachment;

class ClothSub
{
  public:
    virtual ~ClothSub()
    {
    }
};

class ClothDescription
{
  public:
    char pad0[0xd8];
    std::vector<ClothAttachment> attachments;
    ClothSub *unkE8;
    std::wstring unkEC;
    ~ClothDescription();
};

} // namespace GraphicsStructures

// FUNCTION: 0x005B3980
GraphicsStructures::ClothDescription::~ClothDescription()
{
    delete unkE8;
}

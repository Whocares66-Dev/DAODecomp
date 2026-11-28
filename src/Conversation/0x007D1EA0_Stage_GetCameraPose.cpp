#include <xmmintrin.h>
#include "Gff4/TemplateView.h"

namespace std
{
struct wstring
{
    void *proxy;
    union {
        wchar_t buffer[8];
        wchar_t *heap;
    } storage;
    unsigned size;
    unsigned capacity;

    wstring();
    ~wstring();
    wstring &operator=(const wstring &other);
};

template <class T> class vector;
} // namespace std

namespace ECBase
{
struct ECString
{
    std::wstring text;
    void Split(const wchar_t *delimiters, std::vector<std::wstring> *out);
};
} // namespace ECBase

struct __declspec(align(16)) Vector3f
{
    float x, y, z, w;
};

struct Quaternion
{
    float x, y, z, w;

    __forceinline void Assign(const Quaternion &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
    }
};

namespace Gff4
{
struct ImageView;
struct StructReader
{
    ImageView *image;
    unsigned imageSize;
    unsigned typeIndex;
    char *dataPtr;

    TemplateView GetTemplateView();
    Vector3f *ReadFloatVector3(Vector3f *out, const void *field, const float *fallback);
    Quaternion ReadFloatVector4ById(unsigned id, const void *fallback);
    float ReadFloat(void *field, const float *fallback);
    unsigned char ReadByte(void *field, const unsigned char *fallback);
    ECBase::ECString ReadWStringById(unsigned id, const std::wstring &fallback);

    __forceinline float ReadFloatById(unsigned id, const float &fallback)
    {
        void *field = GetTemplateView().FindFieldById(id);
        return ReadFloat(field, &fallback);
    }

    __forceinline unsigned char ReadByteById(unsigned id, const unsigned char &fallback)
    {
        void *field = GetTemplateView().FindFieldById(id);
        return ReadByte(field, &fallback);
    }
};
} // namespace Gff4

class Stage
{
  public:
    void *data;
    unsigned size;

    void FindCameraByTag(Gff4::StructReader *out, const wchar_t *tag);
    bool GetCameraPose(size_t tagAddress, Vector3f &position, Quaternion &orientation, float &fov,
                       std::wstring &firstTag, std::wstring &secondTag, std::vector<std::wstring> &lookList,
                       unsigned &lookType);
};

// FUNCTION: 0x007D1EA0
bool Stage::GetCameraPose(size_t tagAddress, Vector3f &position, Quaternion &orientation, float &fov,
                          std::wstring &firstTag, std::wstring &secondTag, std::vector<std::wstring> &lookList,
                          unsigned &lookType)
{
    // Keeping the tag address as a word here reproduces VC8's /GS parameter
    // copies.
    const size_t tagValue = tagAddress;
    const wchar_t *text;
    if (reinterpret_cast<const std::wstring *>(tagValue)->capacity >= 8)
        text = reinterpret_cast<const std::wstring *>(tagValue)->storage.heap;
    else
        text = reinterpret_cast<const std::wstring *>(tagValue)->storage.buffer;
    Gff4::StructReader camera;
    FindCameraByTag(&camera, text);
    if (camera.dataPtr)
    {
        Vector3f fallback;
        {
            fallback.x = 0.0f;
            fallback.y = 0.0f;
            fallback.z = 0.0f;
            Vector3f value;
            camera.ReadFloatVector3(&value, camera.GetTemplateView().FindFieldById(4), &fallback.x);
            *reinterpret_cast<__m128 *>(&position) = *reinterpret_cast<const __m128 *>(&value);
            fallback.x = 0.0f;
            fallback.y = 0.0f;
            fallback.z = 0.0f;
            fallback.w = 1.0f;
            orientation.Assign(camera.ReadFloatVector4ById(5, &fallback));
        }
        fov = camera.ReadFloatById(0x2afb, 0.0f);
        lookType = camera.ReadByteById(0x2b01, 0);
        firstTag = camera.ReadWStringById(0x2afe, std::wstring()).text;
        secondTag = camera.ReadWStringById(0x2aff, std::wstring()).text;
        ECBase::ECString names = camera.ReadWStringById(0x2b00, std::wstring());
        names.Split(L" ", &lookList);
        return true;
    }
    return false;
}

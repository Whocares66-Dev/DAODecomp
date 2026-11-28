// Candidate for 0x007993C0 CCTrigger::ReadFields.

#include <windows.h>
#include <xmmintrin.h>

namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    wstring(const wchar_t *s);
    ~wstring();
    wstring &operator=(const wstring &other);
};
} // namespace std

namespace Math
{
class Vector4f
{
  public:
    Vector4f();
    float x;
    float y;
    float z;
    float w;
};
} // namespace Math

struct __declspec(align(16)) Vec4a
{
    float x;
    float y;
    float z;
    float w;
};

class CResGFF
{
  public:
    std::wstring ReadFieldCExoString(unsigned int *structHandle, const char *label, int *success,
                                     const std::wstring &def);
    unsigned int ReadFieldDWORD(unsigned int *structHandle, const char *label, int *success, unsigned int defaultValue);
    unsigned char ReadFieldBYTE(unsigned int *structHandle, const char *label, int *success, int defaultValue);
    float ReadFieldFLOAT(unsigned int *structHandle, const char *label, int *success, float defaultValue);
    int GetList(void *outList, unsigned int *structHandle, const char *label);
    unsigned int GetListCount(void *list);
    int GetListElement(unsigned int *outStruct, void *list, unsigned int index);
    unsigned int GetStructType(unsigned int *structHandle);
};

class CCObject
{
  public:
    virtual ~CCObject();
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
    virtual int ReadFields(CResGFF *gff, unsigned int *structHandle, unsigned int flags);
    virtual void vf60();
    virtual void vf64();
    char pad0[0x120 - 4];
    Math::Vector4f position;
    char pad1[0x440 - 0x130];
    void SetTag(const std::wstring &tag);
};

class CCTrigger : public CCObject
{
  public:
    virtual int ReadFields(CResGFF *gff, unsigned int *structHandle, unsigned int flags);
    std::wstring linkedTo;        // 0x440
    unsigned char linkedToFlags;  // 0x45C
    std::wstring keyName;         // 0x460
    int autoRemoveKey;            // 0x47C
    int trapOneShot;              // 0x480
    unsigned char cursor;         // 0x484
    float highlightHeight;        // 0x488
    int pointCount;               // 0x48C
    Math::Vector4f *points;       // 0x490
    int outlineCount;             // 0x494
    unsigned int *outlineIndices; // 0x498
    int pad_049C;                 // 0x49C
    unsigned int creatorId;       // 0x4A0

    __forceinline unsigned int GetCreatorId() const
    {
        return creatorId;
    }
    __forceinline int GetTrapOneShot() const
    {
        return trapOneShot;
    }
};

// FUNCTION: 0x007993C0
int CCTrigger::ReadFields(CResGFF *gff, unsigned int *structHandle, unsigned int flags)
{
    int success;
    CCObject::ReadFields(gff, structHandle, flags);
    {
        std::wstring def(L"");
        this->SetTag(gff->ReadFieldCExoString(structHandle, "Tag", &success, def));
    }
    this->creatorId = gff->ReadFieldDWORD(structHandle, "CreatorId", &success, GetCreatorId());
    this->trapOneShot = gff->ReadFieldBYTE(structHandle, "TrapOneShot", &success, GetTrapOneShot());
    {
        struct
        {
            char list[20];
            std::wstring linked;
        } geometry;
        {
            std::wstring def(L"");
            geometry.linked = gff->ReadFieldCExoString(structHandle, "LinkedTo", &success, def);
        }
        if (success == 1)
        {
            this->linkedTo = geometry.linked;
        }
        this->linkedToFlags = gff->ReadFieldBYTE(structHandle, "LinkedToFlags", &success, 0);
        unsigned int autoRemove = gff->ReadFieldBYTE(structHandle, "AutoRemoveKey", &success, 0);
        if (success == 1)
        {
            this->autoRemoveKey = autoRemove;
        }
        {
            std::wstring def(L"");
            this->keyName = gff->ReadFieldCExoString(structHandle, "KeyName", &success, def);
        }
        this->cursor = gff->ReadFieldBYTE(structHandle, "Cursor", &success, 0);
        float highlight = gff->ReadFieldFLOAT(structHandle, "HighlightHeight", &success, 0.1f);
        if (highlight > 0.0f)
        {
            this->highlightHeight = highlight;
        }
        if (gff->GetList(geometry.list, structHandle, "Geometry") != 0)
        {
            unsigned int count = gff->GetListCount(geometry.list);
            this->pointCount = count;
            this->outlineCount = count;
            if (this->points != 0)
            {
                delete this->points;
                this->points = 0;
            }
            if (this->outlineIndices != 0)
            {
                delete this->outlineIndices;
                this->outlineIndices = 0;
            }
            Math::Vector4f *pts = new Math::Vector4f[this->pointCount];
            this->points = pts;
            this->outlineIndices = new unsigned int[this->pointCount];
            int i = 0;
            if (this->pointCount > 0)
            {
                int off = 0;
                do
                {
                    unsigned int elem;
                    if (gff->GetListElement(&elem, geometry.list, i) != 0 && gff->GetStructType(&elem) == 3)
                    {
                        Vec4a p;
                        p.x = gff->ReadFieldFLOAT(&elem, "XPoint", &success, 0.0f);
                        p.y = gff->ReadFieldFLOAT(&elem, "YPoint", &success, 0.0f);
                        p.z = gff->ReadFieldFLOAT(&elem, "ZPoint", &success, 0.0f);
                        __m128 point = *(__m128 *)&p;
                        __m128 origin = *(__m128 *)&this->position;
                        __m128 *target = (__m128 *)((char *)this->points + off);
                        *target = _mm_add_ps(origin, point);
                        this->outlineIndices[i] = i;
                    }
                    off += 0x10;
                    ++i;
                } while (i < this->pointCount);
            }
        }
        this->vf64();
    }
    return 1;
}

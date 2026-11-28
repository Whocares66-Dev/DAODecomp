#include <stddef.h>
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)

void *operator new(unsigned int size);
void operator delete(void *p) throw();

namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    wstring(const wchar_t *s);
    ~wstring();
    void operator=(const wstring &other);
    unsigned int find(const wchar_t *s, unsigned int pos);
};
template <class T> struct vector
{
    void push_back(const T &v);
    __forceinline void Append(const T &v)
    {
        push_back(v);
    }
};
} // namespace std

namespace stdext
{
template <class K, class V> struct hash_map
{
    V &operator[](const K &key);
    __forceinline V &Get(const K &key)
    {
        return operator[](key);
    }
};
} // namespace stdext

namespace ECBase
{
struct ECString
{
    void Assign(const wchar_t *s);
    std::wstring Left(unsigned int count);
};
} // namespace ECBase

namespace Gff4
{
class ImageView
{
  public:
    void *GetRootStructReader(void *out);
    int *data;
    unsigned size;
    __forceinline bool HasGff4Header()
    {
        return data != 0 && size > 0x1c && data[0] == 0x20464647 && data[1] == 0x302e3456;
    }
};

class StructReader
{
  public:
    void *image;
    int imageSize;
    int unk8;
    void *dataPtr;
    TemplateView GetTemplateView();
    const wchar_t *ReadStringPtr(void *field, void *def);
    void *MakeListReader(void *valueRef, void *result);
};
class ListReader
{
  public:
    void *dataPtr;
    void *image;
    int imageSize;
    int unkC;
    __forceinline unsigned GetCount() const
    {
        if (dataPtr)
            return *(unsigned *)dataPtr;
        return 0;
    }
    void GetStructElement(void *out, unsigned int index);
};
} // namespace Gff4

namespace GraphicsStructures
{
class MorphNodeXMLBuilder
{
  public:
    char pad0[0x14];
    float f14, f18, f1C;
    int f20, f24, f28;
    unsigned char f2C;
    unsigned char pad1[3];
    int f30;
    std::wstring key;
    int padEnd[6];
    MorphNodeXMLBuilder(void *owner);
    ~MorphNodeXMLBuilder();
};

class NodeInfo
{
  public:
    int unk0;
    float v04, v08, v0C;
    int v10, v14, v18;
    unsigned char v1C;
    int v20;
};

class Morph
{
  public:
    int pad0[4];
    void *unk10;
    void *unk14;
    int pad1[(0x180 - 0x18) / 4];
    Morph(void *manager, int mostDerived);
    bool Load(void *pair);
    bool ReadNode(void *node);
};
} // namespace GraphicsStructures

extern std::wstring g_morphNameAttribute;
extern const wchar_t g_morphBuilderMorExtension[];
namespace Gff4
{
void *ReadStringPtrAt(void *base, int offset);
}

// FUNCTION: 0x005895D0
bool GraphicsStructures::Morph::Load(void *pair)
{
    int *data = *(int **)pair;
    unsigned int count = 0;
    bool ok;
    if (!((Gff4::ImageView *)pair)->HasGff4Header())
    {
        return false;
    }
    {
        unk10 = new Morph(unk14, 1);
        if (unk10 == 0)
        {
            return false;
        }
        {
            Gff4::ListReader list;
            struct StringListReader
            {
                void *base;
                int off;
                __forceinline unsigned GetCount(void *p) const
                {
                    if (p && off != -1)
                        return *(unsigned *)((char *)p + off);
                    return 0;
                }
            } ld;
            Gff4::StructReader c4;
            ((Gff4::ImageView *)pair)->GetRootStructReader(&c4);
            ld.base = 0;
            void *field = c4.GetTemplateView().FindFieldById(2);
            const wchar_t *s = c4.ReadStringPtr(field, &ld.base);
            ((ECBase::ECString *)((char *)unk10 + 8))->Assign(s);
            unsigned int pos = ((std::wstring *)((char *)unk10 + 8))->find(g_morphBuilderMorExtension, 0);
            if (pos != 0xffffffff)
            {
                ((std::wstring *)((char *)unk10 + 8))->operator=(((ECBase::ECString *)((char *)unk10 + 8))->Left(pos));
            }
            field = c4.GetTemplateView().FindFieldById(0x59d8);
            c4.MakeListReader(&ld, field);
            void *pM = ld.base;
            int off0 = ld.off;
            int iv = off0 + 4;
            for (; count < ld.GetCount(pM); count++, iv += 4)
            {
                const wchar_t *p = (const wchar_t *)Gff4::ReadStringPtrAt(pM, iv);
                std::wstring tmp(p);
                ((std::vector<std::wstring> *)((char *)unk10 + 0x90))->Append(tmp);
            }
            field = c4.GetTemplateView().FindFieldById(0x59d9);
            c4.MakeListReader(&ld, field);
            pM = ld.base;
            off0 = ld.off;
            count = 0;
            iv = off0 + 4;
            for (; count < ld.GetCount(pM); count++, iv += 4)
            {
                const wchar_t *p = (const wchar_t *)Gff4::ReadStringPtrAt(pM, iv);
                std::wstring tmp(p);
                ((std::vector<std::wstring> *)((char *)unk10 + 0xa0))->Append(tmp);
            }
            ok = true;
            field = c4.GetTemplateView().FindFieldById(0x59da);
            unsigned int a8;
            if (field == 0 || (int)(*(int *)((char *)c4.dataPtr + *(int *)((char *)field + 8))) == -1)
            {
                list.dataPtr = 0;
                list.image = 0;
                list.imageSize = 0;
                list.unkC = 0xffffffff;
            }
            else
            {
                int iv2 = *(int *)((char *)c4.dataPtr + *(int *)((char *)field + 8));
                unsigned elemSize = *(unsigned short *)((char *)field + 4);
                list.dataPtr = (char *)c4.image + iv2 + *(int *)((char *)c4.image + 0x18);
                list.image = c4.image;
                list.imageSize = c4.imageSize;
                list.unkC = elemSize;
            }
            for (count = 0; count < list.GetCount(); count++)
            {
                Gff4::StructReader n;
                list.GetStructElement(&n, count);
                GraphicsStructures::MorphNodeXMLBuilder b(unk14);
                if (((GraphicsStructures::Morph *)&b)->ReadNode(&n))
                {
                    GraphicsStructures::NodeInfo &ni =
                        ((stdext::hash_map<std::wstring, GraphicsStructures::NodeInfo> *)((char *)unk10 + 0x24))
                            ->Get(b.key);
                    ni.v04 = b.f14;
                    ni.v08 = b.f18;
                    ni.v0C = b.f1C;
                    ni.v10 = b.f20;
                    ni.v14 = b.f24;
                    ni.v18 = b.f28;
                    ni.v1C = b.f2C;
                    ni.v20 = b.f30;
                }
                else
                {
                    ok = false;
                }
            }
        }
    }
    return ok;
}

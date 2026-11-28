#include <intrin.h>
#include <new>
#include "Gff4/TemplateView.h"
#include "Graphics/IMemoryFootprint.h"
#include "GraphicsStructures/VertexElement.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECString.h"

void __cdecl _invalid_parameter_noinfo();

namespace std
{

template <class T> struct vector
{
    int pad0;
    T *first;
    T *last;
    T *end;

    vector(unsigned);
    void push_back(const T &);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }

    __forceinline unsigned size() const
    {
        return first ? last - first : 0;
    }
    __forceinline T &operator[](unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
} // namespace std

namespace ECBase
{

template <class T> struct ECDynArray
{
    static T s_default;
};
} // namespace ECBase

namespace Gff4
{
struct V3
{
    float x, y, z;
    __forceinline V3 &operator=(const V3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};

__declspec(align(16)) struct V4
{
    float x, y, z, w;
};

struct ListPtr
{
    unsigned *base;
    unsigned offset;
};

struct ImageView;
struct ListReader;
struct StructReader
{
    ImageView *image;
    unsigned imageSize;
    unsigned typeIndex;
    char *dataPtr;

    TemplateView *GetTemplateView(void *out);
    __declspec(noalias) const wchar_t *ReadStringPtr(void *field, const wchar_t *const *fallback);
    __declspec(noalias) unsigned ReadDword(void *field, const unsigned *fallback);
    __declspec(noalias) float ReadFloat(void *field, const float *fallback);
    V3 ReadFloatVector3(const void *field, const float *fallback);
    void *GetListReaderById(ListPtr *out, unsigned id);
    void *ReadList(ListReader *out, void *field);
    void *MakeListReader(ListPtr *out, void *field);

    const wchar_t *StringById(unsigned id, const wchar_t *const &fallback);
    float FloatById(unsigned id, const float &fallback);
    void MakeListById(ListPtr *out, unsigned id);
};

struct ListReader
{
    unsigned *first;
    unsigned unk4, unk8, unkC;
    StructReader GetStructElement(unsigned index);
    __forceinline unsigned GetCount() const
    {
        return first ? *first : 0;
    }
};

void *CopyFloatVector4At(V4 *out, void *base, int offset);

__forceinline const wchar_t *StructReader::StringById(unsigned id, const wchar_t *const &fallback)
{
    TemplateView view;
    void *field = GetTemplateView(&view)->FindFieldById(id);
    return ReadStringPtr(field, &fallback);
}

__forceinline unsigned DwordById(StructReader *reader, unsigned id, const unsigned &fallback)
{
    TemplateView view;
    void *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadDword(field, &fallback);
}

__forceinline V3 Vector3ById(StructReader *reader, unsigned id)
{
    V4 zero;
    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    TemplateView view;
    return reader->ReadFloatVector3(reader->GetTemplateView(&view)->FindFieldById(id), &zero.x);
}

__forceinline void ListById(StructReader *reader, ListReader *out, unsigned id)
{
    TemplateView view;
    reader->ReadList(out, reader->GetTemplateView(&view)->FindFieldById(id));
}

__forceinline float StructReader::FloatById(unsigned id, const float &fallback)
{
    TemplateView view;
    void *field = GetTemplateView(&view)->FindFieldById(id);
    return ReadFloat(field, &fallback);
}

__forceinline void StructReader::MakeListById(ListPtr *out, unsigned id)
{
    TemplateView view;
    MakeListReader(out, GetTemplateView(&view)->FindFieldById(id));
}

__forceinline unsigned RawCount(unsigned *base, unsigned offset)
{
    return base && offset != ~0u ? *reinterpret_cast<unsigned *>(reinterpret_cast<char *>(base) + offset) : 0;
}
} // namespace Gff4

namespace Graphics
{
class GraphicsDriver
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void *CreateVertexBuffer(void *data, unsigned size, int, int, int, int);
};

class MaterialObject
{
  public:
    char pad[0x158];
    MaterialObject(GraphicsDriver *, int);
    void SetFloatParameter(const ECBase::ECString *, float);
    void SetVector4Parameter(const ECBase::ECString *, Math::VectorUA4f *);
    void SetVector4ArrayParameter(const ECBase::ECString *, std::vector<Math::VectorUA4f> *);
    void SetTextureParameterByName(const ECBase::ECString *, const ECBase::ECString *);
};
} // namespace Graphics

namespace GraphicsStructures
{
unsigned __cdecl GetVertexStride(VertexElement *);

class Morph
{
  public:
    class NodeInfo : public Graphics::IMemoryFootprint
    {
      public:
        virtual ~NodeInfo();
        virtual void GetMemoryFootprint(int *, int *);
        Gff4::V3 translation;
        void *buffer;
        VertexElement *elements;
        unsigned count;
        int unk1C;
        Graphics::MaterialObject *material;
        void Release(Graphics::GraphicsDriver *);
    };

    char pad0[0x10];
    NodeInfo node;
    ECBase::ECString name;
    char pad50[0x10];
    Graphics::GraphicsDriver *manager;
    bool dirty;

    bool ReadNode(Gff4::StructReader *reader);
};
} // namespace GraphicsStructures

// FUNCTION: 0x00588A60
bool GraphicsStructures::Morph::ReadNode(Gff4::StructReader *reader)
{
    name.Assign(reader->StringById(2, 0));
    node.translation = Gff4::Vector3ById(reader, 4);

    if (manager)
    {
        node.count = Gff4::DwordById(reader, 0x1f4d, 0u);
        if (node.count > 0)
        {
            node.elements = new VertexElement[2];
            if (!node.elements)
            {
                node.Release(manager);
                return false;
            }
            node.elements[0].stream = 0;
            node.elements[0].unk4 = 0;
            node.elements[0].unk8 = 3;
            node.elements[0].usage = 0;
            node.elements[0].usageIndex = 0;
            node.elements[0].unk14 = 0;
            node.elements[1].stream = -1;

            unsigned stride = GetVertexStride(node.elements);
            unsigned size = node.count;
            size *= stride;
            Gff4::ListPtr data;
            reader->GetListReaderById(&data, 0x1f58);
            unsigned char *bufferData = reinterpret_cast<unsigned char *>(data.base);
            unsigned bufferOffset = data.offset;
            void *bytes = bufferOffset + bufferData + sizeof(unsigned);
            node.buffer = manager->CreateVertexBuffer(bytes, size, 2, 1, 0, 0);
            dirty = true;
        }

        Gff4::ListReader textures, vectors, floats;
        Gff4::ListById(reader, &textures, 0x59dc);
        Gff4::ListById(reader, &vectors, 0x59dd);
        Gff4::ListById(reader, &floats, 0x59de);

        if (textures.GetCount() > 0 || vectors.GetCount() > 0 || floats.GetCount() > 0)
        {
            node.material = new Graphics::MaterialObject(manager, 1);
            for (unsigned i = 0; i < floats.GetCount(); ++i)
            {
                ECBase::ECString key(floats.GetStructElement(i).StringById(2, 0));
                float value = floats.GetStructElement(i).FloatById(0x59df, 0.0f);
                node.material->SetFloatParameter(&key, value);
            }

            for (unsigned i = 0; i < vectors.GetCount(); ++i)
            {
                ECBase::ECString key(vectors.GetStructElement(i).StringById(2, 0));
                Gff4::ListPtr data;
                vectors.GetStructElement(i).MakeListById(&data, 0x11);
                unsigned *base = data.base;
                if (base && data.offset != ~0u &&
                    *reinterpret_cast<unsigned *>(reinterpret_cast<char *>(base) + data.offset) > 0)
                {
                    std::vector<Math::VectorUA4f> values(0);
                    unsigned byteOffset = data.offset;
                    unsigned j = 0;
                    byteOffset += sizeof(unsigned);
                    for (; j < (_ReadBarrier(), __assume(data.offset != ~0u), Gff4::RawCount(base, data.offset));
                         ++j, byteOffset += sizeof(Gff4::V4))
                    {
                        Gff4::V4 v;
                        Gff4::CopyFloatVector4At(&v, base, byteOffset);
                        Math::VectorUA4f value(&v);
                        values.push_back(value);
                    }

                    if ((__assume(data.offset != ~0u), Gff4::RawCount(base, data.offset)) > 1)
                        node.material->SetVector4ArrayParameter(&key, &values);
                    else
                        node.material->SetVector4Parameter(
                            &key, values.size() ? &values[0] : &ECBase::ECDynArray<Math::VectorUA4f>::s_default);
                }
            }

            for (unsigned i = 0; i < textures.GetCount(); ++i)
            {
                ECBase::ECString key(textures.GetStructElement(i).StringById(2, 0));
                ECBase::ECString text(textures.GetStructElement(i).StringById(0x59db, 0));
                if (text.size())
                    node.material->SetTextureParameterByName(&key, &text);
            }
        }
    }
    return true;
}

#include "Math/Vector4f.h"
#include "XML_Document_Node.h"
#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"
#include "Gff4/TemplateView.h"
#include <map>
#include "ECBase/ECDynArray.h"
#include "WideStringStream.h"

class String : public ECBase::ECString
{
  public:
    __forceinline String(const wchar_t *s) : ECBase::ECString(s)
    {
    }
    __forceinline String(const char *s) : ECBase::ECString(s)
    {
    }
    int WideToLong();
    float WideToFloat();
    void *FUN_004C4BE0(void *);
};
class AttributeString : public String
{
  public:
    __forceinline AttributeString(const wchar_t *s) : String(s)
    {
    }
    __forceinline AttributeString(const char *s) : String(s)
    {
    }
    __forceinline ECBase::ECString &AsDefault()
    {
        return *this;
    }
};
unsigned char __fastcall FUN_004D29D0(void *);
__forceinline void *GetField(Gff4::FlatRef *out, unsigned id)
{
    Gff4::TemplateView view;
    return ((Gff4::TemplateView *)out->GetTemplateView(&view))->FindFieldById(id);
}
namespace Core
{
template <class K, class V> class Map
{
  public:
    struct Iterator
    {
        typename std::multimap<K, V>::const_iterator it;
        bool valid;
    };
    void Begin(Iterator &i) const
    {
        if (entries.size())
        {
            i.it = entries.begin();
            i.valid = true;
        }
        else
            i.valid = false;
    }
    const V &Value(const Iterator &i) const
    {
        return i.valid ? i.it->second : defaultValue;
    }
    void Next(Iterator &i) const
    {
        if (i.valid)
        {
            i.it._Inc();
            if (i.it == entries.end())
                i.valid = false;
        }
    }
    std::multimap<K, V> entries;
    K defaultKey;
    V defaultValue;
};
} // namespace Core

class GraphicsStructures
{
  public:
    char pad0[0xd0];
    unsigned int unkD0;
    Core::Map<ECBase::ECString, Gff4::FlatRef> nameMap;
    void ReadXMLModelHierarchy(XML_Document_Node *, Gff4::FlatRef *, bool);
    __forceinline void PopulateNodeIndices(Gff4::FlatRef *out);
    void ParseVector3Text(const ECBase::ECString &, float *);
    int CreateStringList(unsigned, void *);
    // 0x00599C40: the vector's first element, or null when it is empty (out of
    // line in the exe; a free function under LTCG, the vector in ecx).
    // GraphicsStructures is a class in this file, so the template is a static
    // member.
    template <class T> static T *VectorFrontOrNull(ECBase::ECDynArray<T> &v);
};
extern ECBase::ECString g_emptyString;
__forceinline int ToLong(ECBase::ECString &s)
{
    return ((ECBase::ECString *)&s)->WideToLong();
}
__forceinline float ToFloat(ECBase::ECString &s)
{
    return ((ECBase::ECString *)&s)->WideToFloat();
}

__forceinline void SetFloat(Gff4::FlatRef *out, unsigned id, const float &value)
{
    out->SetFloatField(GetField(out, id), &value);
}
__forceinline void SetByte(Gff4::FlatRef *out, unsigned id, const unsigned char &value)
{
    out->SetByteField(GetField(out, id), &value);
}

__forceinline void SetDword(Gff4::FlatRef *out, unsigned id, const unsigned &value)
{
    out->SetDwordField(GetField(out, id), &value);
}
__forceinline void SetOffset(Gff4::FlatRef *out, unsigned id, unsigned value)
{
    out->SetOffsetField(GetField(out, id), value);
}
namespace Math
{
struct Vector3f
{
    float x, y, z;
    int unkC;
    Vector3f() : x(0.0), y(0.0), z(0.0)
    {
    }
};

} // namespace Math
__forceinline void SetVector(Gff4::FlatRef *out, unsigned id, const Math::Vector4f &value)
{
    out->SetVector4Field(GetField(out, id), &value.x);
}
__forceinline void GraphicsStructures::PopulateNodeIndices(Gff4::FlatRef *out)
{
    unsigned index = 0;
    Core::Map<ECBase::ECString, Gff4::FlatRef>::Iterator it;
    for (nameMap.Begin(it); it.valid; nameMap.Next(it), ++index)
    {
        Gff4::FlatRef *item = const_cast<Gff4::FlatRef *>(&nameMap.Value(it));
        SetDword(item, 0x1882, index);
    }
    SetDword(out, 0x1883, index);
}
// LTCG: the exe builds the wstringstream through 0x004D2A20 with no arguments,
// calls VectorFrontOrNull 0x00599C40 with the vector in ecx, and leaves the
// vector's and the stream's destructors out of line (0x004072E0); per file VC8
// pushes the stream's mode, passes the vector on the stack and inlines both
// destructors. Otherwise this compiles to the original (checked with a
// member-form stand-in, not kept). Set aside for the whole-program build.
// FUNCTION: 0x0059DE20
void GraphicsStructures::ReadXMLModelHierarchy(XML_Document_Node *node, Gff4::FlatRef *out, bool flag)
{
    out->SetStringField(6000, &node->GetAttribute(AttributeString(L"Name"), g_emptyString));
    if (flag)
    {
        out->SetStringField(0x1775, &node->GetAttribute(AttributeString(L"ModelDataName"), g_emptyString));
        ECBase::ECDynArray<ECBase::ECString> meshes(0);
        WideStringStream stream;
        ECBase::ECString word;
        stream.ResetWideStringStream(node->GetAttribute(AttributeString(L"ReferencedMeshes"), g_emptyString));
        while (FUN_004D29D0(&stream) != 1)
        {
            ((String *)&word)->FUN_004C4BE0(&stream);
            meshes.push_back(word);
        }
        unsigned count = meshes.size();
        GraphicsStructures *file = (GraphicsStructures *)out->file;
        unsigned list = file->CreateStringList(count, VectorFrontOrNull(meshes));
        SetOffset(out, 0x18a2, list);
        out->SetStringField(0x1868, &node->GetAttribute(AttributeString(L"FXActorName"), g_emptyString));
        SetDword(out, 0x1870, unkD0);
        if (ToLong(node->GetAttribute(AttributeString("UseRemoteMaterial"), AttributeString(L"0").AsDefault())) != 0)
        {
            Math::Vector3f xyz;
            ParseVector3Text(node->GetAttribute(AttributeString(L"RemoteMaterialTintColor"),
                                                AttributeString(L"1 1 1 1").AsDefault()),
                             &xyz.x);
            SetVector(out, 0x18bc, Math::Vector4f(xyz.x, xyz.y, xyz.z, 1.0f));
            out->SetStringField(0x18b7,
                                &node->GetAttribute(AttributeString(L"RemoteMaterialDecalName"), g_emptyString));
            SetFloat(out, 0x18b8,
                     ToFloat(node->GetAttribute(AttributeString(L"RemoteMaterialFresnelFalloff"),
                                                AttributeString(L"0").AsDefault())));
            SetByte(out, 0x18b9,
                    ToLong(node->GetAttribute(AttributeString(L"RemoteMaterialInvertFresnel"),
                                              AttributeString(L"0").AsDefault())) != 0);
            SetFloat(out, 0x18bb,
                     ToFloat(node->GetAttribute(AttributeString(L"RemoteMaterialAlpha"),
                                                AttributeString(L"1").AsDefault())));
        }
        ECBase::ECString presim(node->GetAttribute(AttributeString(L"PreSimulateTime"), g_emptyString));
        if (presim.length())
        {
            SetFloat(out, 0x18bd, ((ECBase::ECString *)&presim)->WideToFloat());
        }
        PopulateNodeIndices(out);
    }
}

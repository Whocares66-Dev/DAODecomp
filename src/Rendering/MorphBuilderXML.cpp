// MorphBuilderXML.cpp: the original translation unit 0x00587D50..0x00589CAF (tools/tu_map.py),
// functions in exe order (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/MorphBuilderXML.h"

#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/ReadFloatVector3.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObject.h"
#include "GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "GraphicsStructures/MorphPartXMLBuilder.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "GraphicsStructures/TransformBuilder.h"
#include "GraphicsStructures/VertexElement.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Online/NameValueMap.h"
#include "Resources.h"
#include "WideStringStream.h"
#include <string.h>
#include <wchar.h>

inline void StoreVector(Math::Vector4f &out, const float &x, const float &y, const float &z)
{
    Math::Vector4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    out.v = v.v;
}

// FontBuilderXML2.cpp owns the out-of-line get(wchar_t &) at 0x004D29A0.
extern template std::wistream &std::wistream::get(wchar_t &ch);

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements);
} // namespace GraphicsStructures

// The end iterator names the VC8 list that owns the attribute nodes.
// Its sentinel links to the first entry when the map is nonempty.
typedef Online::NameValueMap::_Mylist AttributeList;
template <class Node> static inline Online::NameValueMap::Cursor FirstAttribute(Node *head, const AttributeList *list)
{
    Online::NameValueMap::iterator first(static_cast<Node *>(head->_Next), list);
    return Online::NameValueMap::Cursor(first, true);
}

ECBase::ECString g_morphBuilderMorExtension(L".mor");

ECBase::ECString g_morphNameAttribute(L"Name");

static __forceinline Graphics::MaterialObject *MakeMaterial(Graphics::GraphicsDriver *p)
{
    Graphics::MaterialObject *materialObject;
    if (p == 0)
        materialObject = 0;
    else
        materialObject = new Graphics::MaterialObject(p);
    return materialObject;
}

// FUNCTION: 0x005567E0 ECBase::ECDynArray<float>::Clear

// FUNCTION: 0x00587BD0
GraphicsStructures::MorphBuilderXML::MorphBuilderXML(Graphics::GraphicsDriver *owner)
    : morph(0), owner(owner), parseState(0)
{
}

// FUNCTION: 0x00587C00
GraphicsStructures::MorphBuilderXML::~MorphBuilderXML()
{
    morph = 0;
    parseState = 0;
}

// FUNCTION: 0x00587C20
GraphicsStructures::Morph *GraphicsStructures::MorphBuilderXML::TakeMorph()
{
    Morph *p = morph;
    morph = 0;
    parseState = 0;
    return p;
}

// FUNCTION: 0x00587C30
GraphicsStructures::MaterialObjectInstancePropertiesBuilder::MaterialObjectInstancePropertiesBuilder(
    Graphics::GraphicsDriver *makeMaterialObject)
    : builder(0, (materialObject = MakeMaterial(makeMaterialObject)))
{
}

// FUNCTION: 0x00587CD0
void GraphicsStructures::MaterialObjectInstancePropertiesBuilder::ReadAttributes(Online::NameValueMap *attributeMap)
{
    StartChildElement(L"MaterialObject", attributeMap);
}

// FUNCTION: 0x00587CF0
void GraphicsStructures::MaterialObjectInstancePropertiesBuilder::EndElement(const wchar_t *name)
{
    if (materialObject != 0)
    {
        if (_wcsicmp(name, L"MaterialObjectParameters") == 0)
        {
            builder.EndElement(L"MaterialObject");
            return;
        }
        builder.EndElement(name);
    }
}

// FUNCTION: 0x00587D30
int Gff4::ListReader::IsValid()
{
    if (listAddress != 0 && fieldBase != -1)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00587D50
GraphicsStructures::MorphPartXMLBuilder::MorphPartXMLBuilder()
{
}

// FUNCTION: 0x00587DB0
GraphicsStructures::MorphPartXMLBuilder::~MorphPartXMLBuilder()
{
}

// FUNCTION: 0x00587E10 GraphicsStructures::MorphPartXMLBuilder::`scalar deleting destructor'

// FUNCTION: 0x00587E30
GraphicsStructures::MaterialObjectInstancePropertiesBuilder::~MaterialObjectInstancePropertiesBuilder()
{
}

// FUNCTION: 0x00587ED0 ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder* >::At

namespace Gff4
{
// FUNCTION: 0x00587F00
inline __declspec(noinline) float *CopyFloatVector3(float *__restrict dst, const void *base, int offset)
{
    const float *values = reinterpret_cast<const float *>(static_cast<const char *>(base) + offset);
    dst[0] = values[0];
    dst[1] = values[1];
    dst[2] = values[2];
    return dst;
}
} // namespace Gff4

// FUNCTION: 0x00587F20 Gff4::StructReader::ReadFloatVector3

// FUNCTION: 0x00587F90
void GraphicsStructures::TransformBuilder::ApplyToMatrix(Math::Matrix4x4f &matrix, Math::Vector4f &rotation,
                                                         Math::Vector4f &translation, Math::Vector4f &scale)
{
    if (flagA)
    {
        Math::Vector4f values;
        unsigned n = size();
        for (unsigned i = 0; i < n; ++i)
            values.v.m128_f32[i] = TransformBuilder_data[i];
        Math::VectorUA4f q(&values.x);
        rotation.x = q.x;
        rotation.y = q.y;
        rotation.z = q.z;
        rotation.w = q.w;
        Math::Matrix4x4f m;
        Math::Matrix4x4f::FromQuaternion(m.m, &q.x);
        for (unsigned i = 0; i < 4; ++i)
            for (unsigned j = 0; j < 3; ++j)
            {
                if (i == j)
                    matrix.m[i * 4 + j] *= m.m[i * 4 + j];
                else
                    matrix.m[i * 4 + j] = m.m[i * 4 + j];
            }
    }
    else if (flagB)
    {
        float &scaleX = matrix.m00;
        scaleX *= TransformBuilder_data[0];
        float &scaleY = matrix.m11;
        scaleY *= TransformBuilder_data[0];
        float &scaleZ = matrix.m22;
        scaleZ *= TransformBuilder_data[0];
        StoreVector(scale, TransformBuilder_data[0], TransformBuilder_data[0], TransformBuilder_data[0]);
    }
    else
    {
        matrix.m03 = TransformBuilder_data[0];
        matrix.m13 = TransformBuilder_data[1];
        matrix.m23 = TransformBuilder_data[2];
        StoreVector(translation, TransformBuilder_data[0], TransformBuilder_data[1], TransformBuilder_data[2]);
    }
}

// FUNCTION: 0x00588290
__declspec(noinline) Math::Vector4f *Gff4::StructReader::ReadFloatVector3ById(Math::Vector4f *outVector3, int fieldId,
                                                                              const float *defaultValue)
{
    Gff4::TemplateView buf;
    ReadFloatVector3(outVector3, GetTemplateView(&buf)->FindFieldById(fieldId), defaultValue);
    return outVector3;
}

// FUNCTION: 0x005882D0
void *GraphicsStructures::MaterialObjectInstancePropertiesBuilder::StartChildElement(const wchar_t *name,
                                                                                     Online::NameValueMap *attributeMap)
{
    if (materialObject != 0)
    {
        const wchar_t **list = new const wchar_t *[attributeMap->size() * 2 + 1];
        list[attributeMap->size() * 2] = 0;
        if (!attributeMap->empty())
        {
            Online::NameValueMap::iterator end = attributeMap->end();
            Online::NameValueMap::Cursor cursor =
                FirstAttribute(end._Mynode(), static_cast<const AttributeList *>(end._Mycont));
            const wchar_t **output = list;
            do
            {
                output[0] = attributeMap->GetKey(cursor).c_str();
                output[1] = attributeMap->GetValue(cursor).c_str();
                attributeMap->Next(cursor);
                output += 2;
            } while (cursor.second);
        }
        builder.StartElement(name, list);
        delete[] list;
    }
    return this;
}

// FUNCTION: 0x00588410
GraphicsStructures::MorphNodeXMLBuilder::~MorphNodeXMLBuilder()
{
    list.DestroyAll(false);
}

// FUNCTION: 0x00588490
bool GraphicsStructures::MorphNodeXMLBuilder::EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child,
                                                              bool *done)
{
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder *sb = static_cast<StreamDataXMLBuilder *>(child);
        bool flag = sb->isEmpty;
        if (!flag && sb->HasSemantic())
        {
            list.push_back(sb);
            *done = false;
        }
        else
        {
            *done = true;
        }
        StreamDataXMLBuilder::ClearFullPrecisionPositions();
        return true;
    }
    if (_wcsicmp(name, L"Translation") == 0)
    {
        Math::Matrix4x4f matrix;
        Math::Vector4f rotation;
        Math::Vector4f translation;
        translation.x = 0.0f;
        translation.y = 0.0f;
        translation.z = 0.0f;
        Math::Vector4f scale;
        static_cast<TransformBuilder *>(child)->ApplyToMatrix(matrix, rotation, translation, scale);
        nodeInfo.translation.x = translation.x;
        nodeInfo.translation.y = translation.y;
        nodeInfo.translation.z = translation.z;
        *done = true;
        return true;
    }
    if (_wcsicmp(name, L"MaterialObjectParameters") == 0)
    {
        nodeInfo.material = static_cast<MaterialObjectInstancePropertiesBuilder *>(child)->materialObject;
        *done = true;
        return true;
    }
    return false;
}

// FUNCTION: 0x005885B0
void GraphicsStructures::MorphNodeXMLBuilder::EndElement(const wchar_t *unused)
{
    if (list.InlineSize() == 0 || owner == 0)
    {
        flag64 = true;
        return;
    }
    unsigned int n = list.InlineSize();
    VertexElement *p = new VertexElement[n + 1];
    nodeInfo.vertexDeclaration = p;
    if (p == 0)
    {
        list.DestroyAll(false);
        nodeInfo.Release(owner);
        return;
    }
    nodeInfo.vertexCount = (*list.At(0))->GetElementCount();
    int total = 0;
    unsigned int i = 0;
    for (; i < list.InlineSize(); ++i)
    {
        StreamDataXMLBuilder *s = list[i];
        if (s->GetElementCount() != nodeInfo.vertexCount)
        {
            list.DestroyAll(false);
            nodeInfo.Release(owner);
            return;
        }
        nodeInfo.vertexDeclaration[i].stream = 0;
        nodeInfo.vertexDeclaration[i].offset = total;
        total += s->GetStride();
        nodeInfo.vertexDeclaration[i].type = s->GetDataType();
        nodeInfo.vertexDeclaration[i].usage = s->GetUsage();
        nodeInfo.vertexDeclaration[i].usageIndex = 0;
        nodeInfo.vertexDeclaration[i].method = 0;
    }
    nodeInfo.vertexDeclaration[i].stream = -1;
    {
        unsigned int bytes = nodeInfo.vertexCount * total;
        char *data = static_cast<char *>(::operator new(bytes));
        if (data == 0)
        {
            list.DestroyAll(false);
            nodeInfo.Release(owner);
            return;
        }
        unsigned int j = 0;
        for (; j < list.InlineSize(); ++j)
        {
            StreamDataXMLBuilder *s = list[j];
            int k = 0;
            int cnt = s->GetElementCount();
            if (0 < cnt)
            {
                int dst = 0;
                do
                {
                    int offset = s->GetStride() * k;
                    memcpy(data + nodeInfo.vertexDeclaration[j].offset + dst, s->GetVertexData() + offset,
                           s->GetStride());
                    ++k;
                    dst += total;
                } while (k < s->GetElementCount());
            }
        }
        nodeInfo.vertexStream = owner->CreateVertexStream(data, bytes, 2, 1, false, false);
        flag64 = true;
        ::operator delete(data);
        list.DestroyAll(false);
        return;
    }
}

// FUNCTION: 0x005888A0
GraphicsStructures::MorphNodeXMLBuilder::MorphNodeXMLBuilder(Graphics::GraphicsDriver *owner) : list(0)
{
    this->owner = owner;
    flag64 = false;
}

// folded in the exe with Stub::GetAddress_0x10 (0x00818630)
GraphicsStructures::Morph::NodeInfo *GraphicsStructures::MorphNodeXMLBuilder::vf18()
{
    return &nodeInfo;
}

// FUNCTION: 0x00588960
GraphicsStructures::TransformBuilder::TransformBuilder(bool a, bool b)
    : XMLParser3000::XMLNodeBuilder(), TransformBuilder_data(0), flagA(a), flagB(b)
{
}

// FUNCTION: 0x005889F0
GraphicsStructures::TransformBuilder::~TransformBuilder()
{
    TransformBuilder_data.Clear(false);
}

static inline const wchar_t *ReadNodeString(Gff4::StructReader *reader, unsigned int id, const wchar_t *fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadStringPtr(field, &fallback);
}

static inline unsigned int ReadNodeDword(Gff4::StructReader *reader, unsigned int id, unsigned int fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadDword(field, &fallback);
}

static inline float ReadNodeFloat(Gff4::StructReader *reader, unsigned int id, float fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadFloat(field, &fallback);
}

static inline void ReadNodeList(Gff4::StructReader *reader, Gff4::ListReader *list, unsigned int id)
{
    Gff4::TemplateView view;
    reader->ReadList(list, reader->GetTemplateView(&view)->FindFieldById(id));
}

static inline void ReadNodeListPointer(Gff4::StructReader *reader, Gff4::StructReader::ListPointer *list,
                                       unsigned int id)
{
    Gff4::TemplateView view;
    reader->MakeListReader(list, reader->GetTemplateView(&view)->FindFieldById(id));
}

static __forceinline unsigned int ListCountAt(const char *data, unsigned int offset)
{
    return data && offset != ~0u ? *Gff4::StructReader::ListPointer::HeaderAt(data, offset) : 0;
}

static inline Vector3 ReadNodeTranslation(Gff4::StructReader *reader, unsigned int id)
{
    Math::Vector4f read;
    Math::Vector4f zero(0.0f, 0.0f, 0.0f);
    Gff4::TemplateView view;
    reader->ReadFloatVector3(&read, reader->GetTemplateView(&view)->FindFieldById(id), &zero.x);
    Vector3 result;
    result.x = read.x;
    result.y = read.y;
    result.z = read.z;
    return result;
}

static inline void AssignReadTranslation(Vector3 &out, const Vector3 &value)
{
    out.x = value.x;
    out.y = value.y;
    out.z = value.z;
}

// FUNCTION: 0x00588A60
bool GraphicsStructures::MorphNodeXMLBuilder::ReadNode(Gff4::StructReader *reader)
{
    morphName.Assign(ReadNodeString(reader, Gff4::FieldId::Name, 0));
    AssignReadTranslation(nodeInfo.translation, ReadNodeTranslation(reader, Gff4::FieldId::Position));

    if (owner)
    {
        nodeInfo.vertexCount = ReadNodeDword(reader, Gff4::FieldId::MeshStreamVertexCount, 0u);
        if (nodeInfo.vertexCount > 0)
        {
            nodeInfo.vertexDeclaration = new VertexElement[2];
            if (!nodeInfo.vertexDeclaration)
            {
                nodeInfo.Release(owner);
                return false;
            }
            nodeInfo.vertexDeclaration[0].stream = 0;
            nodeInfo.vertexDeclaration[0].offset = 0;
            nodeInfo.vertexDeclaration[0].type = 3;
            nodeInfo.vertexDeclaration[0].usage = 0;
            nodeInfo.vertexDeclaration[0].usageIndex = 0;
            nodeInfo.vertexDeclaration[0].method = 0;
            nodeInfo.vertexDeclaration[1].stream = -1;

            unsigned stride = GetVertexStride(nodeInfo.vertexDeclaration);
            unsigned size = nodeInfo.vertexCount;
            size *= stride;
            Gff4::StructReader::ListPointer data;
            reader->GetListReaderById(&data, Gff4::FieldId::MeshStreamVertexData);
            void *bytes = data.data + data.offset + sizeof(unsigned);
            nodeInfo.vertexStream = owner->CreateVertexStream(bytes, size, 2, 1, false, false);
            flag64 = true;
        }

        Gff4::ListReader textures, floats, vectors;
        ReadNodeList(reader, &textures, Gff4::FieldId::MorphTextureParam);
        ReadNodeList(reader, &vectors, Gff4::FieldId::MorphVector4fParam);
        ReadNodeList(reader, &floats, Gff4::FieldId::MorphFloatParam);

        if (ListCount(textures) > 0 || ListCount(vectors) > 0 || ListCount(floats) > 0)
        {
            nodeInfo.material = new Graphics::MaterialObject(owner);
            for (unsigned i = 0; i < ListCount(floats); ++i)
            {
                ECBase::ECString key(ReadNodeString(&floats.GetStructElement(i), Gff4::FieldId::Name, 0));
                float value = ReadNodeFloat(&floats.GetStructElement(i), Gff4::FieldId::MorphFloatParamValue, 0.0f);
                nodeInfo.material->SetFloatParameter(&key, value);
            }

            for (unsigned i = 0; i < ListCount(vectors); ++i)
            {
                ECBase::ECString key(ReadNodeString(&vectors.GetStructElement(i), Gff4::FieldId::Name, 0));
                Gff4::StructReader::ListPointer data;
                ReadNodeListPointer(&vectors.GetStructElement(i), &data, Gff4::FieldId::Vector4fList);
                char *base = data.data;
                if (ListCountAt(base, data.offset) > 0)
                {
                    ECBase::ECDynArray<Math::VectorUA4f> values(0);
                    unsigned byteOffset = data.offset;
                    unsigned j = 0;
                    byteOffset += sizeof(unsigned);
                    for (; j < ListCountAt(base, data.offset); ++j, byteOffset += sizeof(Math::Vector4f))
                    {
                        Math::Vector4f vector;
                        Gff4::CopyFloatVector4At(&vector, base, byteOffset);
                        Math::VectorUA4f value(&vector);
                        values.push_back(value);
                    }

                    if (ListCountAt(base, data.offset) > 1)
                        nodeInfo.material->SetVector4ArrayParameter(&key, &values);
                    else
                        nodeInfo.material->SetVector4Parameter(&key, values[0]);
                }
            }

            for (unsigned i = 0; i < ListCount(textures); ++i)
            {
                ECBase::ECString key(ReadNodeString(&textures.GetStructElement(i), Gff4::FieldId::Name, 0));
                ECBase::ECString resourceName(
                    ReadNodeString(&textures.GetStructElement(i), Gff4::FieldId::MorphTextureName, 0));
                if (resourceName.size())
                    nodeInfo.material->SetTextureParameterByName(&key, &resourceName);
            }
        }
    }
    return true;
}

// FUNCTION: 0x005890F0
void *GraphicsStructures::MorphBuilderXML::StartChildElement(const wchar_t *name, Online::NameValueMap *attributeMap)
{
    if (_wcsicmp(name, L"Morph") == 0)
    {
        if (parseState == 0)
        {
            parseState = 1;
            ReadAttributes(attributeMap);
            return this;
        }
    }
    else if (_wcsicmp(name, L"Part") == 0)
    {
        // Part and TintFile share both ReadAttributes calls in GOG at 0x005891B5 and 0x005891BF.
        if (parseState == 1)
        {
            MorphPartXMLBuilder *part = new MorphPartXMLBuilder();
            part->ReadAttributes(attributeMap);
            part->ReadAttributes(attributeMap);
            return part;
        }
    }
    else if (_wcsicmp(name, L"TintFile") == 0)
    {
        if (parseState == 1)
        {
            MorphPartXMLBuilder *part = new MorphPartXMLBuilder();
            part->ReadAttributes(attributeMap);
            part->ReadAttributes(attributeMap);
            return part;
        }
    }
    else if (_wcsicmp(name, L"MeshHierarchy") == 0 && parseState == 1)
    {
        MorphNodeXMLBuilder *p = new MorphNodeXMLBuilder(owner);
        if (p == 0)
        {
            parseState = 3;
            delete morph;
            morph = 0;
        }
        else
        {
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    return 0;
}

// FUNCTION: 0x005892C0
void *GraphicsStructures::MorphNodeXMLBuilder::StartChildElement(const wchar_t *name,
                                                                 Online::NameValueMap *attributeMap)
{
    XMLParser3000::XMLNodeBuilder *obj = 0;
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder::SetFullPrecisionPositions(true);
        StreamDataXMLBuilder *b = new StreamDataXMLBuilder(attributeMap);
        if (b)
            obj = b;
        if (!obj)
            return 0;
        obj->ReadAttributes(attributeMap);
        return obj;
    }
    if (_wcsicmp(name, L"Translation") == 0)
    {
        obj = new TransformBuilder(false, false);
        if (!obj)
            return 0;
        obj->ReadAttributes(attributeMap);
    }
    else if (_wcsicmp(name, L"MaterialObjectParameters") == 0)
    {
        obj = new MaterialObjectInstancePropertiesBuilder(owner);
        if (!obj)
            return 0;
        obj->ReadAttributes(attributeMap);
    }
    return obj;
}

// FUNCTION: 0x00589420 GraphicsStructures::TransformBuilder::`scalar deleting destructor'

// FUNCTION: 0x00589440
void GraphicsStructures::TransformBuilder::ParseFloatList()
{
    WideStringStream ss;
    wchar_t ch;
    float v;
    const wchar_t *savedText = XMLNodeBuilder_data.buffer;
    ss.stream.clear();
    ss.stream << savedText;
    for (;;)
    {
        int d = iswdigit(ss.Peek());
        while (!d && (wchar_t)ss.Peek() != L'.' && (wchar_t)ss.Peek() != L'-' && !ss.AtEnd())
        {
            ss.stream.get(ch);
            d = iswdigit(ss.Peek());
        }
        if (ss.AtEnd() == 1)
            break;
        ss.stream >> v;
        TransformBuilder_data.push_back(v);
    }
}

namespace GraphicsStructures
{
static inline unsigned StringListCount(const Gff4::StructReader::ListPointer &list, const char *base)
{
    if (!base || list.offset == ~0u)
        return 0;
    unsigned result;
    memcpy(&result, base + list.offset, sizeof(result));
    return result;
}

static inline int MorphListOffset(const Gff4::StructReader &reader, const Gff4::Field &field)
{
    int offset;
    memcpy(&offset, reader.dataPtr + field.offset, sizeof(offset));
    return offset;
}

static inline void InitMorphNodeList(Gff4::ListReader &list, const Gff4::StructReader &reader, const Gff4::Field *field)
{
    if (!field || MorphListOffset(reader, *field) == -1)
    {
        list.base = 0;
        list.image = 0;
        list.imageSize = 0;
        list.elementType = ~0u;
    }
    else
    {
        const int offset = MorphListOffset(reader, *field);
        const unsigned type = static_cast<unsigned short>(field->typeWord);
        list.base = reader.image->Data() + offset;
        list.image = reader.image;
        list.imageSize = reader.imageSize;
        list.elementType = type;
    }
}

// These two inlined calls preserve VC8's string-temporary layout and push_back
// argument order in both name-list loops.
static inline void AppendMorphEntry(ECBase::ECDynArray<ECBase::ECString> &names, const ECBase::ECString &name)
{
    names.push_back(name);
}

static __forceinline void AppendMorphName(Morph *const &morph, ECBase::ECString name, bool tint)
{
    const ECBase::ECString &entry = name;
    if (tint)
        AppendMorphEntry(morph->tintFileNames, entry);
    else
        AppendMorphEntry(morph->partNames, entry);
}

static inline Morph::NodeInfo &GetMorphNode(Morph::NodeMap &nodes, const ECBase::ECString &name)
{
    return nodes[name];
}

// FUNCTION: 0x005895D0
bool MorphBuilderXML::Load(const Gff4::ImageView *source)
{
    Gff4::ImageView *image = const_cast<Gff4::ImageView *>(source);
    unsigned int count = 0;
    bool ok;
    if (!image->IsValid())
        return false;

    morph = new Morph(owner);
    if (!morph)
        return false;

    {
        Gff4::ListReader list;
        Gff4::StructReader::ListPointer names;
        Gff4::StructReader root;
        image->GetRootStructReader(&root);
        const wchar_t *defaultName = 0;
        Gff4::Field *field = root.GetTemplateView().FindFieldById(Gff4::FieldId::Name);
        const wchar_t *name = root.ReadStringPtr(field, &defaultName);
        morph->name.Assign(name);
        unsigned int pos = morph->name.find(g_morphBuilderMorExtension, 0);
        if (pos != ~0u)
            morph->name = morph->name.Left(pos);

        field = root.GetTemplateView().FindFieldById(Gff4::FieldId::MorphParts);
        root.MakeListReader(&names, field);
        char *base = names.data;
        unsigned int offset = names.offset;
        unsigned int elementOffset = offset + sizeof(unsigned int);
        for (; count < StringListCount(names, base); ++count, elementOffset += sizeof(unsigned int))
        {
            const wchar_t *partName = Gff4::ReadStringPtrAt(base, elementOffset);
            AppendMorphName(morph, ECBase::ECString(partName), false);
        }

        field = root.GetTemplateView().FindFieldById(Gff4::FieldId::MorphTintFileNames);
        root.MakeListReader(&names, field);
        base = names.data;
        offset = names.offset;
        count = 0;
        elementOffset = offset + sizeof(unsigned int);
        for (; count < StringListCount(names, base); ++count, elementOffset += sizeof(unsigned int))
        {
            const wchar_t *tintName = Gff4::ReadStringPtrAt(base, elementOffset);
            AppendMorphName(morph, ECBase::ECString(tintName), true);
        }

        ok = true;
        field = root.GetTemplateView().FindFieldById(Gff4::FieldId::MorphNodes);
        InitMorphNodeList(list, root, field);
        for (count = 0; count < ListCount(list); ++count)
        {
            Gff4::StructReader reader = list.GetStructElement(count);
            MorphNodeXMLBuilder builder(owner);
            if (builder.ReadNode(&reader))
            {
                Morph::NodeInfo &node = GetMorphNode(morph->nodes, builder.morphName);
                node.translation.x = builder.nodeInfo.translation.x;
                node.translation.y = builder.nodeInfo.translation.y;
                node.translation.z = builder.nodeInfo.translation.z;
                node.vertexStream = builder.nodeInfo.vertexStream;
                node.vertexDeclaration = builder.nodeInfo.vertexDeclaration;
                node.vertexCount = builder.nodeInfo.vertexCount;
                node.hasVertexDeltas = builder.nodeInfo.hasVertexDeltas;
                node.material = builder.nodeInfo.material;
            }
            else
            {
                ok = false;
            }
        }
    }
    return ok;
}

} // namespace GraphicsStructures

// FUNCTION: 0x005899A0
bool GraphicsStructures::MorphBuilderXML::EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child,
                                                          bool *done)
{
    if (_wcsicmp(name, L"Morph") == 0)
    {
        *done = false;
        if (parseState == 1)
        {
            parseState = 2;
            return true;
        }
    }
    else
    {
        if (_wcsicmp(name, L"Part") == 0)
        {
            *done = true;
            const MorphPartXMLBuilder *part = static_cast<const MorphPartXMLBuilder *>(child);
            if (part->morphName.empty() || !morph->partNames.Contains(part->morphName))
            {
                morph->partNames.push_back(part->morphName);
            }
            return true;
        }
        if (_wcsicmp(name, L"TintFile") == 0)
        {
            *done = true;
            const MorphPartXMLBuilder *part = static_cast<const MorphPartXMLBuilder *>(child);
            morph->tintFileNames.push_back(part->morphName);
            return true;
        }
        if (_wcsicmp(name, L"MeshHierarchy") == 0)
        {
            *done = true;
            MorphNodeXMLBuilder *c = static_cast<MorphNodeXMLBuilder *>(child);
            if (c->flag64)
            {
                if (!morph->nodes.Contains(c->morphName))
                {
                    Morph::NodeMap *m = &morph->nodes;
                    Morph::NodeInfo &n = m->operator[](c->morphName);
                    Morph::NodeInfo *other = c->vf18();
                    n = *other;
                }
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00589AD0
void GraphicsStructures::TransformBuilder::EndElement(const wchar_t *name)
{
    if (_wcsicmp(name, L"Translation") != 0)
    {
        if (_wcsicmp(name, L"Rotation") != 0)
        {
            if (_wcsicmp(name, L"Scale") != 0)
            {
                return;
            }
        }
    }
    ParseFloatList();
}

// FUNCTION: 0x00589B20
bool GraphicsStructures::MorphBuilderXML::Load(const Resources *resourceHandle)
{
    Resources *r = const_cast<Resources *>(resourceHandle);
    if (r->resource == 0)
    {
        return false;
    }
    int size = r->Size();
    Gff4::ImageView src(r->Data(), size);
    return Load(&src);
}

// FUNCTION: 0x00589B70
void GraphicsStructures::MorphBuilderXML::ReadAttributes(Online::NameValueMap *attributeMap)
{
    morph = new GraphicsStructures::Morph(owner);
    if (morph == 0)
    {
        parseState = 3;
        return;
    }
    morph->name = (*attributeMap)[g_morphNameAttribute];
    unsigned int pos = morph->name.find(g_morphBuilderMorExtension, 0);
    if (pos != 0xffffffff)
    {
        morph->name = morph->name.Left(pos);
    }
}

// FUNCTION: 0x00589C70
void GraphicsStructures::MorphPartXMLBuilder::ReadAttributes(Online::NameValueMap *attributeMap)
{
    morphName = (*attributeMap)[g_morphNameAttribute];
}

// FUNCTION: 0x00589C90
void GraphicsStructures::MorphNodeXMLBuilder::ReadAttributes(Online::NameValueMap *attributeMap)
{
    morphName = (*attributeMap)[g_morphNameAttribute];
}

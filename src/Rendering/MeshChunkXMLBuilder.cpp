// The original translation unit of the object 0x0057F410..0x005832B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "GraphicsStructures/MeshXMLBuilder.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/Math.h"
#include "Math_FloatsToHalfFloats.h"
#include "Gff4/FlatListRef.h"
#include "Gff4/FieldIds.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "Online/NameValueMap.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "Graphics/VertexRenderStream.h"
#include "GraphicsStructures/MeshBuilderXML2.h"
#include "WideStringStream.h"
#include <dao_x87.h>
#include <algorithm>
#include <d3d9.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

// Use the stream readers and the attribute map insertion already instantiated
// in other translation units.
extern template std::wistream &std::wistream::get(wchar_t &ch);
extern template std::wistream &std::wistream::operator>>(int &);
extern template std::wistream &std::wistream::operator>>(unsigned int &);
extern template std::wistream &std::wistream::operator>>(short &);
extern template std::wistream &std::wistream::operator>>(unsigned short &);
extern template std::wistream &std::wistream::operator>>(float &);

extern template std::pair<Online::NameValueMap::_Mybase::iterator, bool> Online::NameValueMap::_Mybase::insert(
    const Online::NameValueMap::_Mybase::value_type &);

static inline void SetOffsetById(Gff4::FlatRef &r, Gff4::TemplateView &tv, unsigned int id, unsigned int val)
{
    r.SetOffsetField(r.GetTemplateView(&tv)->FindFieldById(id), val);
}

static inline void SetByteById(Gff4::FlatRef &r, Gff4::TemplateView &tv, unsigned int id, unsigned char val)
{
    r.SetByteField(r.GetTemplateView(&tv)->FindFieldById(id), &val);
}

namespace Gff4
{
inline unsigned int FlatListRef::GetCount()
{
    if (offset == -1)
        return 0;
    const unsigned char *base;
    FlatFile *f = file;
    unsigned char *first = f->data.RawFirst();
    if (first != 0)
    {
        unsigned char *last = f->data.RawLast();
        if (last - first != 0)
        {
            if (first > last)
                _invalid_parameter_noinfo();
            if (first >= f->data.RawLast())
                _invalid_parameter_noinfo();
            base = first;
        }
        else
        {
            base = 0;
        }
    }
    else
    {
        base = 0;
    }
    unsigned int count;
    memcpy(&count, base + offset, sizeof(count));
    return count;
}

} // namespace Gff4

namespace GraphicsStructures
{
inline unsigned int AllocStructList(Gff4::FlatFile *file, unsigned int templateIndex, unsigned int count)
{
    return file->AllocStructArray(templateIndex, count, 0);
}

// XML attribute readers check for an empty map before calling lower_bound (0x00A28B50).
inline bool HasAttribute(Online::NameValueMap &map, const ECBase::ECString &key)
{
    if (map.empty())
        return false;
    Online::NameValueMap::iterator end = map.end();
    Online::NameValueMap::iterator it = map.lower_bound(key);
    if (it != end)
        return true;
    return false;
}

} // namespace GraphicsStructures

inline void WriteDwordField(Gff4::FlatRef *fr, unsigned int id, const unsigned int *v)
{
    Gff4::TemplateView out;
    fr->SetDwordField(fr->GetTemplateView(&out)->FindFieldById(id), v);
}

int g_meshVertexDeclaratorTemplate = 0;
int g_meshChunkBoundsTemplate = 0;
int g_meshChunkTemplate = 0;
static int s_additionalStreamTemplate = 0;

typedef std::vector<GraphicsStructures::StreamDataXMLBuilder *>::iterator StreamIterator;

// FUNCTION: 0x0057F410
void *GraphicsStructures::MeshChunkXMLBuilder::StartChildElement(const wchar_t *name, Online::NameValueMap *attrs)
{
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder *b = new StreamDataXMLBuilder(attrs);
        XMLParser3000::XMLNodeBuilder *sub = b;
        sub->ReadAttributes(attrs);
        return sub;
    }
    return 0;
}

namespace GraphicsStructures
{

// FUNCTION: 0x0057F4C0
int __cdecl ParseFloatList(const wchar_t *text, void *out, int stride)
{
    char *const first = static_cast<char *>(out);
    char *cur = first;
    int count;
    wchar_t buf[128];
    const wchar_t *walk = text;
    const wchar_t *src = text;
    bool inNum = false;
    buf[0] = 0;
    memset(buf + 1, 0, sizeof(buf) - sizeof(buf[0]));
    wchar_t c = *text;
    count = 0;
    while (c)
    {
        bool isNum = (c >= L'0' && c <= L'9') || c == L'-' || c == L'+' || c == L'.' || c == L'e' || c == L'E';
        if (isNum)
        {
            if (!inNum)
            {
                inNum = true;
                src = walk;
            }
        }
        if ((!isNum && inNum) || (isNum && !walk[1]))
        {
            int n = walk - src;
            if (n >= 127)
                n = 127;
            memcpy(buf, src, n * sizeof(wchar_t));
            buf[n] = 0;
            double d = _wtof(buf);
            float value = static_cast<float>(d);
            memcpy(cur, &value, sizeof(value));
            ++count;
            cur += sizeof(value);
            inNum = false;
        }
        c = *++walk;
    }
    int rem = count % stride;
    if (rem > 0)
    {
        wprintf(L"Incorrect num of floats in input buffer!");
        cur -= rem * sizeof(float);
    }
    return cur - first;
}

} // namespace GraphicsStructures

// FUNCTION: 0x0057F610
void GraphicsStructures::MeshXMLBuilder::SetName(const wchar_t *n)
{
    name.Assign(n);
}

// FUNCTION: 0x0057F620
void GraphicsStructures::MeshXMLBuilder::SetVersion(int value)
{
    version = value;
}

// FUNCTION: 0x0057F630
void GraphicsStructures::MeshChunkXMLBuilder::SetName(const ECBase::ECString &name)
{
    this->name = name;
}

// FUNCTION: 0x0057F640
GraphicsStructures::MeshChunk *GraphicsStructures::MeshChunkXMLBuilder::TakeMeshChunk()
{
    MeshChunk *result = meshChunk;
    meshChunk = 0;
    return result;
}

// FUNCTION: 0x0057F650
bool GraphicsStructures::MeshChunkXMLBuilder::LogOptimization()
{
    int mode = optimizationMode;
    if (mode == 0)
    {
        wprintf(L"No mesh optimization performed.\n");
        return true;
    }
    if (mode == 1)
    {
        wprintf(L"Performing index-buffer optimization.\n");
        return true;
    }
    if (mode == 2)
    {
        wprintf(L"Performing vertex- and index-buffer optimization.\n");
    }
    return true;
}

namespace GraphicsStructures
{
// The index stream holds packed 16-bit or 32-bit values in a byte buffer.
template <class Index> static inline Index ReadIndex(const char *indices, unsigned int i)
{
    Index value;
    memcpy(&value, indices + sizeof(Index) * i, sizeof(value));
    return value;
}

template <class Index>
static inline void FindIndexRange(const char *indices, unsigned int count, unsigned int &minIndex,
                                  unsigned int &maxIndex)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        if (ReadIndex<Index>(indices, i) < minIndex)
        {
            minIndex = ReadIndex<Index>(indices, i);
        }
        if (ReadIndex<Index>(indices, i) > maxIndex)
        {
            maxIndex = ReadIndex<Index>(indices, i);
        }
    }
}

// FUNCTION: 0x0057F6A0
static void FindIndexRange32(const char *indices, unsigned int count, unsigned int &minIndex, unsigned int &maxIndex)
{
    FindIndexRange<unsigned int>(indices, count, minIndex, maxIndex);
}

// FUNCTION: 0x0057F6D0
static void FindIndexRange16(const char *indices, unsigned int count, unsigned int &minIndex, unsigned int &maxIndex)
{
    FindIndexRange<unsigned short>(indices, count, minIndex, maxIndex);
}

} // namespace GraphicsStructures

// FUNCTION: 0x0057F700 Gff4::FlatRef::SetByteField

// FUNCTION: 0x0057F720
void Gff4::FlatRef::SetVector4Field(Field *field, const Math::Vector4f &value)
{
    if (field != 0)
    {
        *static_cast<Math::Vector4f *>(GetFieldPtr(field)) = value;
    }
}

// FUNCTION: 0x0057F750 GraphicsStructures::XMLBuilder::~XMLBuilder

// FUNCTION: 0x0057F780
void GraphicsStructures::MeshXMLBuilder::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"Name") == 0)
            SetName(attributes[i + 1]);
        else if (_wcsicmp(attributes[i], L"Version") == 0)
            SetVersion(_wtoi(attributes[i + 1]));
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x0057F7F0
void GraphicsStructures::MeshChunkXMLBuilder::ReadAttributes(const wchar_t **attributes)
{
    for (int i = 0; attributes[i] != 0; i += 2)
    {
        const wchar_t **p = attributes + i;
        if (_wcsicmp(p[0], L"Name") == 0)
        {
            SetName(p[1]);
        }
        else if (_wcsicmp(p[0], L"optimize") == 0)
        {
            if (_wcsicmp(p[1], L"Indices") == 0)
            {
                optimizationMode = 1;
            }
            else if (_wcsicmp(p[1], L"All") == 0)
            {
                optimizationMode = 2;
            }
            else
            {
                _wcsicmp(p[1], L"None");
                optimizationMode = 0;
            }
        }
    }
}

// FUNCTION: 0x0057F910
bool GraphicsStructures::MeshChunkXMLBuilder::EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child,
                                                              bool *done)
{
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder *streamBuilder = static_cast<StreamDataXMLBuilder *>(child);
        if (!streamBuilder->isEmpty)
        {
            AddStream(streamBuilder);
            *done = false;
        }
        else
        {
            *done = true;
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0057F970 XMLParser2::IBuilder::~IBuilder
// FUNCTION: 0x0057F980 ECBase::ECDynArray<GraphicsStructures::XMLBuilder *>::At

// FUNCTION: 0x0057F9B0
Gff4::FlatRef Gff4::FlatRef::GetFieldRefById(unsigned int id)
{
    Gff4::TemplateView local;
    Field *field = GetTemplateView(&local)->FindFieldById(id);
    FlatRef ref;
    if (field != 0)
    {
        ref.Set(file, static_cast<unsigned short>(field->typeWord), field->offset + dataOffset);
        return ref;
    }
    ref.Set(file, 0, 0);
    return ref;
}

// FUNCTION: 0x0057FA10
void GraphicsStructures::MeshChunkXMLBuilder::WriteBounds(const Math::Vector4f &boxMin, const Math::Vector4f &boxMax,
                                                          const Math::Vector4f &sphere)
{
    Gff4::FlatRef bounds = flatRef.GetFieldRefById(Gff4::FieldId::MeshChunkBounds);
    Gff4::TemplateView view;
    bounds.SetVector4Field(bounds.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MeshBoundsBoxMin), boxMin);
    bounds.SetVector4Field(bounds.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MeshBoundsBoxMax), boxMax);
    bounds.SetVector4Field(bounds.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MeshBoundsSphere), sphere);
}

// FUNCTION: 0x0057FAB0
GraphicsStructures::MeshChunkXMLBuilder::~MeshChunkXMLBuilder()
{
    delete meshChunk;
    for (std::vector<StreamDataXMLBuilder *>::const_iterator it = streams.begin(); it != streams.end(); ++it)
    {
        delete *it;
    }
    delete[] vertexData;
    delete[] indexData;
}

// FUNCTION: 0x0057FBE0
void GraphicsStructures::MeshChunkXMLBuilder::WriteVertexDeclarators(const VertexElement *declarators,
                                                                     unsigned int count)
{
    enum
    {
        MethodView,
        ElementView,
        UsageView,
        OffsetView,
        UsageIndexView,
        TypeView,
        StreamView,
        ViewCount
    };
    Gff4::TemplateView views[ViewCount];
    struct
    {
        Gff4::FlatListRef list;
        unsigned int offset;
    } output;
    output.offset = AllocStructList(flatRef.file, g_meshVertexDeclaratorTemplate, count);
    flatRef.file->GetOffsetFirstRefAt(&output.list, output.offset);
    for (unsigned int i = 0; i < output.list.GetCount(); ++i)
    {
        struct
        {
            unsigned int value;
            Gff4::FlatRef ref;
        } work;
        output.list.GetElement(work.ref, i, views[ElementView]);
        const VertexElement &element = declarators[i];
        Gff4::FlatRef &ref = work.ref;
        unsigned int &value = work.value;
        ref.SetDwordField(
            ref.GetTemplateView(&views[StreamView])->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorStream),
            &element.stream);
        ref.SetDwordField(
            ref.GetTemplateView(&views[OffsetView])->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorOffset),
            &element.offset);
        value = element.type;
        ref.SetDwordField(
            ref.GetTemplateView(&views[TypeView])->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorDatatype), &value);
        value = element.usage;
        ref.SetDwordField(
            ref.GetTemplateView(&views[UsageView])->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorUsage), &value);
        ref.SetDwordField(
            ref.GetTemplateView(&views[UsageIndexView])->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorUsageIndex),
            &element.usageIndex);
        ref.SetDwordField(
            ref.GetTemplateView(&views[MethodView])->FindFieldById(Gff4::FieldId::MeshVertexDeclaratorMethod),
            &element.method);
    }
    flatRef.SetOffsetField(
        flatRef.GetTemplateView(&views[MethodView])->FindFieldById(Gff4::FieldId::MeshChunkVertexDeclarator),
        output.offset);
}

// FUNCTION: 0x0057FE60
void GraphicsStructures::MeshBuilderXML2::CharacterData(const wchar_t *text, int length)
{
    if (!inMeta)
    {
        if (builders.Back()->builderKind == 4)
        {
            StreamDataXMLBuilder *b = static_cast<StreamDataXMLBuilder *>(builders.Back());
            unsigned int need = b->textLength + length;
            if (b->textCapacity <= need + 1)
            {
                unsigned int cap = need * 2 + 2;
                if (cap < 0x1000)
                {
                    cap = 0x1000;
                }
                wchar_t *dst = new wchar_t[cap];
                memset(dst, 0, cap * sizeof(wchar_t));
                b->textCapacity = cap;
                if (b->text != 0)
                {
                    memcpy(dst, b->text, b->textLength * sizeof(wchar_t));
                    delete[] b->text;
                }
                b->text = dst;
            }
            memcpy(b->text + b->textLength, text, length * sizeof(wchar_t));
            b->textLength = b->textLength + length;
            b->text[b->textLength] = 0;
        }
    }
}

// FUNCTION: 0x0057FF30
GraphicsStructures::MeshXMLBuilder::~MeshXMLBuilder()
{
    for (std::vector<MeshChunkXMLBuilder *>::const_iterator it = chunks.begin(); it != chunks.end(); ++it)
        delete *it;
}

// FUNCTION: 0x005800F0
GraphicsStructures::MeshChunkXMLBuilder::MeshChunkXMLBuilder(MeshChunk *meshChunk_, Gff4::FlatRef flatRef_,
                                                             int chunkIndex_, int indexBytes_, int vertexByteOffset_,
                                                             int startIndex_)
    : XMLBuilder(2), meshChunk(meshChunk_), indexFormat(1), chunkIndex(chunkIndex_)
{
    indexBytes = indexBytes_;
    vertexByteOffset = vertexByteOffset_;
    startIndex = startIndex_;
    indexCount = 0;
    vertexCount = 0;
    vertexData = 0;
    indexData = 0;
    optimizationMode = 0;
    buildFailed = false;
    flatRef = flatRef_;
    allVertexStreamsInstanced = false;
}

// FUNCTION: 0x00580240
void GraphicsStructures::MeshXMLBuilder::AddChunk(MeshChunkXMLBuilder *chunkBuilder)
{
    chunks.push_back(chunkBuilder);
}

// FUNCTION: 0x00580250
void GraphicsStructures::MeshChunkXMLBuilder::AddStream(StreamDataXMLBuilder *streamBuilder)
{
    streams.push_back(streamBuilder);
}

// FUNCTION: 0x00580260
unsigned int Gff4::FlatFile::AppendByteArray(unsigned int count, const void *src)
{
    if (count == 0)
    {
        return static_cast<unsigned int>(-1);
    }
    unsigned int r = AppendData(1, 1, src, true, count);
    refs.insert(RefMap::value_type(r, 0x80000000));
    return r;
}

namespace GraphicsStructures
{
// FUNCTION: 0x005802C0
int __cdecl ParseIndexList(const wchar_t *text, int indexType, void *out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    unsigned short *const indices16 = static_cast<unsigned short *>(out);
    unsigned int *const indices32 = static_cast<unsigned int *>(out);
    int n = 0;

    for (;;)
    {
        bool atEnd = ss.AtEnd();
        while (atEnd == 0)
        {
            int d = iswdigit(ss.Peek());
            if (d != 0)
                break;
            wchar_t ch;
            ss.stream.get(ch);
            atEnd = ss.AtEnd();
        }
        atEnd = ss.AtEnd();
        if (atEnd == 1)
        {
            n = n * ((indexType != 0) ? 4 : 2);
            return n;
        }
        if (indexType == 0)
        {
            unsigned short value;
            ss.stream >> value;
            indices16[n] = value;
        }
        else if (indexType == 1)
        {
            unsigned int value;
            ss.stream >> value;
            indices32[n] = value;
        }
        ++n;
    }
}

// FUNCTION: 0x00580410
int __cdecl ParseVertexD3DColor(const wchar_t *text, void *out)
{
    D3DCOLOR *const colors = static_cast<D3DCOLOR *>(out);
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int count = 0;
    for (;;)
    {
        float a, r, g, b;
        wchar_t ch;
        if (ss.AtEnd() == 0)
        {
            do
            {
                if (iswdigit(ss.Peek()) != 0 || ss.Peek() == L'.')
                    break;
                ss.stream.get(ch);
            } while (ss.AtEnd() == 0);
        }
        if (ss.AtEnd() == 1)
        {
            return count * 4;
        }
        ss.stream >> r;
        ss.stream >> g;
        ss.stream >> b;
        ss.stream >> a;
        unsigned int ia = DAO_FloatToInt(a);
        unsigned int ir = DAO_FloatToInt(r);
        unsigned int ig = DAO_FloatToInt(g);
        unsigned int ib = DAO_FloatToInt(b);
        colors[count] = D3DCOLOR_ARGB(ia, ir, ig, ib);
        count++;
    }
}

// FUNCTION: 0x005805A0
int __cdecl ParseVertexUDec3(const wchar_t *text, void *out)
{
    int *const packed = static_cast<int *>(out);
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int count = 0;
    for (;;)
    {
        if (ss.AtEnd() == 0)
        {
            do
            {
                if (iswdigit(ss.Peek()) != 0 || ss.Peek() == L'.')
                    break;
                wchar_t ch;
                ss.stream.get(ch);
            } while (ss.AtEnd() == 0);
        }
        if (ss.AtEnd() == 1)
        {
            return count * 4;
        }
        int p = 0, q = 0, r = 0;
        ss.stream >> p;
        ss.stream >> q;
        ss.stream >> r;
        packed[count] = ((((r & 0x3ff) << 10) | (q & 0x3ff)) << 10) | (p & 0x3ff);
        count++;
    }
}

// FUNCTION: 0x00580720
int __cdecl ParseVertexFloat16(const wchar_t *text, void *out, int count)
{
    unsigned short *const halves = static_cast<unsigned short *>(out);
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int n = 0;
    for (;;)
    {
        while (!ss.AtEnd())
        {
            if (iswdigit(ss.Peek()) || ss.Peek() == L'.' || ss.Peek() == L'-')
            {
                break;
            }
            wchar_t ch;
            ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1)
        {
            return n * count * 2;
        }
        for (int i = 0; i < count; ++i)
        {
            float value;
            ss.stream >> value;
            Math::FloatsToHalfFloats(&halves[n * count + i], &value, 1);
        }
        ++n;
    }
}

// FUNCTION: 0x00580890
int __cdecl ParseVertexInt16(const wchar_t *text, void *out, int count)
{
    short *const components = static_cast<short *>(out);
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int n = 0;
    for (;;)
    {
        while (!ss.AtEnd())
        {
            if (iswdigit(ss.Peek()) || ss.Peek() == L'.' || ss.Peek() == L'-')
            {
                break;
            }
            wchar_t ch;
            ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1)
        {
            return n * count * 2;
        }
        for (int i = 0; i < count; ++i)
        {
            short value;
            ss.stream >> value;
            components[n * count + i] = value;
        }
        ++n;
    }
}

// FUNCTION: 0x005809F0
int __cdecl ParseVertexByte4(const wchar_t *text, void *out)
{
    unsigned char *const bytes = static_cast<unsigned char *>(out);
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int count = 0;
    for (;;)
    {
        while (ss.AtEnd() == 0)
        {
            if (iswdigit(ss.Peek()) || ss.Peek() == L'.')
                break;
            wchar_t ch;
            ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1)
            return count * 4;
        int i = 0;
        do
        {
            unsigned short v;
            ss.stream >> v;
            bytes[count * 4 + i] = static_cast<unsigned char>(v);
            i++;
        } while (i < 4);
        count++;
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x00580B30
void GraphicsStructures::MeshXMLBuilder::WriteVertexAndIndexData(const void *vertices, const void *indices,
                                                                 int vertexBytes, int indexByteCount, bool flag)
{
    Gff4::TemplateView tv;
    Gff4::FlatRef *r = &flatRef40;
    Gff4::FlatFile *file = r->file;
    SetOffsetById(*r, tv, Gff4::FieldId::MeshVertexData, file->AppendByteArray(vertexBytes, vertices));
    SetByteById(*r, tv, Gff4::FieldId::MeshInstancedStream, flag);
    unsigned int indexBytes = indexByteCount;
    if (indexBytes > 0)
    {
        Gff4::FlatFile *file2 = r->file;
        SetOffsetById(*r, tv, Gff4::FieldId::MeshIndexData, file2->AppendByteArray(indexBytes, indices));
    }
}

// FUNCTION: 0x00580BE0
void GraphicsStructures::MeshChunkXMLBuilder::ReadAttributes(Online::NameValueMap *attributeMap)
{
    Online::NameValueMap &map = *attributeMap;
    ECBase::ECString value;
    bool assigned = HasAttribute(map, L"Name") && !(value = map[L"Name"]).empty();
    if (assigned)
        SetName(value);
}

// FUNCTION: 0x00580D60
void GraphicsStructures::MeshBuilderXML2::EndElement(const wchar_t *name)
{
    if (_wcsicmp(name, L"Meta") == 0)
    {
        inMeta = false;
        return;
    }
    XMLBuilder *current = builders.Back();
    int type = current->builderKind;
    if (type == 1)
    {
        MeshXMLBuilder *builder = static_cast<MeshXMLBuilder *>(builders.Back());
        builder->Finish();
        model = builder->TakeModel();
        unsigned int count = chunkOffsets.size();
        unsigned int offset = mesh.AddDwordArray(g_meshChunkTemplate, count, chunkOffsets.DataOrNull());
        Gff4::FlatRef rootBuffer;
        Gff4::FlatRef *root = mesh.GetRootRef(&rootBuffer);
        Gff4::TemplateView viewBuffer;
        root->SetOffsetField(root->GetTemplateView(&viewBuffer)->FindFieldById(Gff4::FieldId::MeshChunks), offset);
        hasResult = true;
        delete builder;
    }
    else if ((current = builders.Back())->builderKind == 2)
    {
        MeshChunkXMLBuilder *builder = static_cast<MeshChunkXMLBuilder *>(builders.Back());
        builder->Finish();
        indexBytes = builder->indexBytes;
        vertexByteOffset = builder->vertexByteOffset;
        startIndex = builder->startIndex;
        if (!builder->buildFailed)
            static_cast<MeshXMLBuilder *>(*builders.At(0))->AddChunk(builder);
        else
            delete builder;
    }
    else if ((current = builders.Back())->builderKind == 4)
    {
        StreamDataXMLBuilder *builder = static_cast<StreamDataXMLBuilder *>(builders.Back());
        builder->graphicsDevice = device;
        if (builder->HasSemantic() == true)
            maxVertexCount = maxVertexCount > builder->GetElementCount() ? maxVertexCount : builder->GetElementCount();
        if (builder->IsIndexData() == true)
            builder->SetVertexCount(maxVertexCount);
        builder->Finish();
        if (builder->isEmpty == 0)
        {
            XMLBuilder **parent = builders.At(builders.size() - 2);
            static_cast<MeshChunkXMLBuilder *>(*parent)->AddStream(builder);
        }
        else
        {
            delete builder;
        }
    }
    builders.pop_back();
}

namespace GraphicsStructures
{
// FUNCTION: 0x00580FB0
int __cdecl ParseVertexElement(const wchar_t *text, int declType, void *out)
{
    switch (declType)
    {
    case D3DDECLTYPE_FLOAT1:
        return ParseFloatList(text, out, 1);
    case D3DDECLTYPE_FLOAT2:
        return ParseFloatList(text, out, 2);
    case D3DDECLTYPE_FLOAT3:
        return ParseFloatList(text, out, 3);
    case D3DDECLTYPE_FLOAT4:
        return ParseFloatList(text, out, 4);
    case D3DDECLTYPE_D3DCOLOR:
        return ParseVertexD3DColor(text, out);
    case D3DDECLTYPE_UBYTE4:
    case D3DDECLTYPE_UBYTE4N:
        return ParseVertexByte4(text, out);
    case D3DDECLTYPE_SHORT2:
    case D3DDECLTYPE_SHORT2N:
        return ParseVertexInt16(text, out, 2);
    case D3DDECLTYPE_SHORT4:
    case D3DDECLTYPE_SHORT4N:
        return ParseVertexInt16(text, out, 4);
    default:
        return 0;
    case D3DDECLTYPE_UDEC3:
    case D3DDECLTYPE_DEC3N:
        return ParseVertexUDec3(text, out);
    case D3DDECLTYPE_FLOAT16_2:
        return ParseVertexFloat16(text, out, 2);
    case D3DDECLTYPE_FLOAT16_4:
        return ParseVertexFloat16(text, out, 4);
    }
}

} // namespace GraphicsStructures

// folded in the exe with Stub::GetDword_0x28 (0x0055CBD0)
int GraphicsStructures::StreamDataXMLBuilder::GetStride()
{
    return stride;
}

// folded in the exe with Stub::GetDword_0x38 (0x00870300)
int GraphicsStructures::StreamDataXMLBuilder::GetPrimitiveType()
{
    return primitiveType;
}

// folded in the exe with GEvent::IsSignaled (0x00507270)
bool GraphicsStructures::StreamDataXMLBuilder::IsIndexData()
{
    return isIndexData;
}

// FUNCTION: 0x005810F0
GraphicsStructures::MeshXMLBuilder::MeshXMLBuilder(
    const Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &modelPointer, Gff4::FlatRef flatRef)
    : XMLBuilder(1), model(modelPointer), flatRef40(flatRef)
{
}

// FUNCTION: 0x00581180
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::MeshXMLBuilder::TakeModel()
{
    Multithreading::SynchSafePointer<GraphicsStructures::Mesh> result(model);
    model = 0;
    return result;
}

// FUNCTION: 0x00581200
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::MeshBuilderXML2::TakeResult()
{
    if (!hasResult)
        return Multithreading::SynchSafePointer<Mesh>(0);
    Multithreading::SynchSafePointer<Mesh> local(model);
    hasResult = false;
    model = 0;
    return local;
}

// FUNCTION: 0x005812B0
void GraphicsStructures::MeshBuilderXML2::StartElement(const wchar_t *name, const wchar_t **attributes)
{

    Gff4::FlatRef ref;
    if (_wcsicmp(name, L"Meta") == 0)
    {
        inMeta = true;
    }
    else if (_wcsicmp(name, L"MODELMESHDATA") == 0)
    {
        builders.push_back(
            new MeshXMLBuilder(Multithreading::SynchSafePointer<Mesh>(new Mesh(device)), *mesh.GetRootRef(&ref)));
        builders.Back()->ReadAttributes(attributes);
    }
    else if (_wcsicmp(name, L"MESHGROUP") == 0)
    {
        unsigned int offset = mesh.AllocStruct(g_meshChunkTemplate, 0);
        chunkOffsets.push_back(offset);
        builders.push_back(new MeshChunkXMLBuilder(new MeshChunk, *mesh.GetRefAtOffset(&ref, offset), chunkIndex,
                                                   indexBytes, vertexByteOffset, startIndex));
        ++chunkIndex;
        builders.Back()->ReadAttributes(attributes);
    }
    else if (_wcsicmp(name, L"DATA") == 0)
    {
        builders.push_back(new StreamDataXMLBuilder);
        builders.Back()->ReadAttributes(attributes);
    }
}

// FUNCTION: 0x00581550
GraphicsStructures::MeshBuilderXML2::~MeshBuilderXML2()
{
    builders.DeleteAll(false);
}

// FUNCTION: 0x005815E0
void GraphicsStructures::MeshXMLBuilder::WriteIndexFormat()
{
    flatRef40.SetStringField(2, &name);
    unsigned int format = model.Get()->indexFormat;
    Gff4::TemplateView view;
    flatRef40.SetDwordField(flatRef40.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MeshIndexFormat), &format);
}

// Even an aligned record advances to the following 16-byte boundary.
static inline unsigned int AlignedChunkBytes(unsigned __int64 bytes)
{
    return 16 + static_cast<unsigned>(bytes) - (static_cast<unsigned>(bytes) & 15);
}

// FUNCTION: 0x00581640
void GraphicsStructures::MeshXMLBuilder::Finish()
{
    model.Get()->name = name;
    model.Get()->version = version;
    unsigned int indexBytes = 0;
    unsigned int vertexBytes = 0;
    unsigned int indexOffset = 0;
    if (!chunks.empty())
    {
        bool submitFlag = false;
        MeshChunkXMLBuilder *firstChunk = chunks.front();
        model.Get()->indexFormat = firstChunk->indexFormat;
        unsigned __int64 chunkBytes;
        std::vector<MeshChunkXMLBuilder *>::iterator it = chunks.begin();
        while (it != chunks.end())
        {
            (*it)->meshChunk->baseVertex = 0;
            (*it)->meshChunk->vertexByteOffset = vertexBytes;
            (*it)->meshChunk->startIndex = indexOffset;

            chunkBytes = ((*it)->indexFormat == 0 ? 2u : 4u) * (*it)->indexCount;
            indexBytes += AlignedChunkBytes(chunkBytes);
            chunkBytes = (*it)->meshChunk->vertexSize * (*it)->vertexCount;
            vertexBytes += AlignedChunkBytes(chunkBytes);
            indexOffset += (*it)->indexCount;
            submitFlag = (*it)->allVertexStreamsInstanced;
            ++it;
        }
        char *vertices = new char[vertexBytes];
        memset(vertices, 0, vertexBytes);
        char *indices = 0;
        if (indexBytes > 0)
        {
            indices = new char[indexBytes];
            memset(indices, 0, indexBytes);
        }
        std::vector<MeshChunkXMLBuilder *>::iterator it2 = chunks.begin();
        while (it2 != chunks.end())
        {
            MeshChunkXMLBuilder *chunk = *it2;
            const unsigned vertexCount = chunk->vertexCount;
            MeshChunk *descriptor = chunk->meshChunk;
            const unsigned bytes = vertexCount * descriptor->vertexSize;
            memcpy(vertices + descriptor->vertexByteOffset, chunk->vertexData, bytes);
            if (static_cast<int>(chunk->meshChunk->indexCount) > 0)
            {
                int size = 2 + 2 * (chunk->indexFormat != 0);
                memcpy(indices + chunk->meshChunk->startIndex * size, chunk->indexData, chunk->indexCount * size);
            }
            MeshChunk *chunkValue = chunk->TakeMeshChunk();
            model.Get()->chunks.push_back(chunkValue);
            ++it2;
        }
        WriteVertexAndIndexData(vertices, indices, vertexBytes, indexBytes, submitFlag);
        if (model.Get()->driver)
        {
            Graphics::VertexRenderStream *vb =
                model.Get()->driver->CreateVertexStream(vertices, vertexBytes, 2, 1, submitFlag, 0);
            model.Get()->deviceBuffer0 = vb;
            if (indexBytes > 0)
            {
                Graphics::GraphicsDriver *driver = model.Get()->driver;
                model.Get()->deviceBuffer1 =
                    driver->CreateIndexStream(indices, indexBytes, 2, model.Get()->indexFormat);
            }
            else
            {
                model.Get()->deviceBuffer1 = 0;
            }
        }
        delete[] vertices;
        delete[] indices;
    }
    WriteIndexFormat();
}

// FUNCTION: 0x00581A00
void GraphicsStructures::MeshChunkXMLBuilder::WriteChunkHeader()
{
    Gff4::FlatRef *fr = &flatRef;
    fr->SetStringField(2, &meshChunk->name);

    unsigned int value;

    WriteDwordField(fr, Gff4::FieldId::MeshChunkVertexSize, &meshChunk->vertexSize);
    WriteDwordField(fr, Gff4::FieldId::MeshChunkVertexCount, &vertexCount);
    WriteDwordField(fr, Gff4::FieldId::MeshChunkIndexCount, &indexCount);

    value = primitiveType;
    WriteDwordField(fr, Gff4::FieldId::MeshChunkPrimitiveType, &value);

    value = indexFormat;
    WriteDwordField(fr, Gff4::FieldId::MeshChunkIndexFormat, &value);

    value = 0;
    WriteDwordField(fr, Gff4::FieldId::MeshChunkBaseVertexIndex, &value);

    WriteDwordField(fr, Gff4::FieldId::MeshChunkVertexOffset, &meshChunk->vertexByteOffset);
    WriteDwordField(fr, Gff4::FieldId::MeshChunkMinIndex, &meshChunk->minVertexIndex);
    WriteDwordField(fr, Gff4::FieldId::MeshChunkVerticesReferenced, &meshChunk->vertexCount);
    WriteDwordField(fr, Gff4::FieldId::MeshChunkStartIndex, &meshChunk->startIndex);

    value = meshChunk->instanceCount;
    WriteDwordField(fr, Gff4::FieldId::MeshChunkInstancesCount, &value);
}

// FUNCTION: 0x00581BE0
void GraphicsStructures::MeshChunkXMLBuilder::Finish()
{
    meshChunk->name = name;

    if (streams.size() == 0)
    {
        buildFailed = true;
        return;
    }

    unsigned int vertexStride = 0;
    VertexElement *elements = new VertexElement[streams.size()];
    std::vector<DeclUsage> seenUsages;

    StreamDataXMLBuilder *countSource = streams[0];
    StreamDataXMLBuilder *freqSource = streams[0];
    vertexCount = freqSource->GetFrequency() * countSource->GetElementCount();
    if (vertexCount == 0)
    {
        delete[] elements;
        buildFailed = true;
        return;
    }

    bool hasIndices = false;
    unsigned int nextStreamIdx = 1;
    ECBase::ECDynArray<char *> extraBufs(0);
    ECBase::ECDynArray<int> extraCounts(0);
    ECBase::ECDynArray<int> extraStrides(0);
    ECBase::ECDynArray<int> extraFreqs(0);
    ECBase::ECDynArray<unsigned char> extraLooping(0);
    ECBase::ECDynArray<unsigned char> extraInstanced(0);

    bool allInstanced = true;
    StreamIterator it;
    for (it = streams.begin(); it != streams.end(); ++it)
    {
        if (!(*it)->HasSemantic() || !(*it)->IsInstanced())
        {
            allInstanced = false;
            break;
        }
    }

    unsigned int elemIdx = 0;
    for (it = streams.begin(); it != streams.end(); ++it)
    {
        if ((*it)->isEmpty == 1)
        {
            buildFailed = true;
            break;
        }
        if ((*it)->HasSemantic() == true)
        {
            bool isMain = false;
            if (allInstanced == true)
            {
                allVertexStreamsInstanced = true;
                meshChunk->instanceCount = (*it)->GetElementCount();
                isMain = true;
            }
            else if ((*it)->GetFrequency() == 1 && (*it)->IsInstanced() != true && (*it)->IsLooping() != true)
            {
                isMain = true;
            }
            if (isMain)
            {
                elements[elemIdx].stream = 0;
                elements[elemIdx].offset = vertexStride;
                vertexStride += (*it)->GetStride();
            }
            else
            {
                elements[elemIdx].stream = nextStreamIdx++;
                elements[elemIdx].offset = 0;
                // The builder queries both virtual accessors again for the allocation.
                int streamBytes = (*it)->GetElementCount() * (*it)->GetStride();
                (void)streamBytes;
                StreamDataXMLBuilder *countSource = (*it);
                StreamDataXMLBuilder *strideSource = (*it);
                char *buf = new char[strideSource->GetStride() * countSource->GetElementCount()];
                memset(buf, 0, (*it)->GetElementCount() * (*it)->GetStride());
                extraBufs.push_back(buf);
                extraStrides.push_back((*it)->GetStride());
                extraFreqs.push_back((*it)->GetFrequency());
                extraCounts.push_back((*it)->GetElementCount());
                if ((*it)->GetFrequency() == 1)
                {
                    if ((*it)->IsLooping() == true)
                    {
                        extraLooping.push_back(1);
                        extraInstanced.push_back(0);
                    }
                    else if ((*it)->IsInstanced() == true)
                    {
                        extraLooping.push_back(0);
                        extraInstanced.push_back(1);
                    }
                    else
                    {
                        extraLooping.push_back(0);
                        extraInstanced.push_back(0);
                    }
                }
                else
                {
                    extraLooping.push_back(0);
                    extraInstanced.push_back(0);
                }
            }
            elements[elemIdx].type = (*it)->GetDataType();
            elements[elemIdx].usage = (*it)->GetUsage();
            elements[elemIdx].usageIndex = std::count(seenUsages.begin(), seenUsages.end(), (*it)->GetUsage());
            seenUsages.push_back((*it)->GetUsage());
            ++elemIdx;
            continue;
        }
        if ((*it)->IsIndexData() == true)
        {
            hasIndices = true;
            indexCount = (*it)->GetIndexCount();
            indexFormat = (*it)->GetIndexType();
            primitiveType = (*it)->GetPrimitiveType();
        }
    }

    if (buildFailed == true)
    {
        delete[] elements;
        unsigned int count = extraBufs.InlineSize();
        for (unsigned int i = 0; i < count; ++i)
        {
            delete[] extraBufs[i];
        }
        return;
    }

    unsigned int numElements = streams.size();
    if (hasIndices == true)
    {
        --numElements;
    }
    elements[numElements].stream = -1;

    meshChunk->vertexSize = vertexStride;
    meshChunk->storedVertexCount = vertexCount;
    meshChunk->indexCount = indexCount;
    meshChunk->primitiveType = primitiveType;
    meshChunk->indexFormat = indexFormat;

    if (!LogOptimization())
    {
        buildFailed = true;
    }

    Math::Vector4f minPos(0.0f, 0.0f, 0.0f);
    Math::Vector4f maxPos(0.0f, 0.0f, 0.0f);
    bool firstPos = true;

    vertexData = new char[vertexCount * vertexStride];
    memset(vertexData, 0, vertexCount * vertexStride);
    indexData = new char[(indexFormat != 0 ? 4 : 2) * indexCount];
    memset(indexData, 0, (indexFormat != 0 ? 4 : 2) * indexCount);

    StreamIterator indexIter;
    unsigned int declIdx = 0;
    for (it = streams.begin(); it != streams.end(); ++it)
    {
        if ((*it)->HasSemantic())
        {
            for (int v = 0; v < (*it)->GetElementCount(); ++v)
            {
                bool isMain = false;
                if (allInstanced == true)
                {
                    isMain = true;
                }
                else if ((*it)->GetFrequency() == 1 && (*it)->IsInstanced() != true && (*it)->IsLooping() != true)
                {
                    isMain = true;
                }
                if (isMain)
                {
                    memcpy(vertexData + elements[declIdx].offset + v * vertexStride,
                           (*it)->GetVertexData() + v * (*it)->GetStride(), (*it)->GetStride());
                    if (elements[declIdx].usage == D3DDECLUSAGE_POSITION)
                    {
                        Math::Vector4f pos(0.0f, 0.0f, 0.0f);
                        if (elements[declIdx].type == D3DDECLTYPE_FLOAT4 ||
                            elements[declIdx].type == D3DDECLTYPE_FLOAT3)
                        {
                            const char *xyz = (*it)->GetVertexData() + v * (*it)->GetStride();
                            Math::Vector4f tmp;
                            if (!xyz)
                            {
                                memset(&tmp.x, 0, 3 * sizeof(float));
                            }
                            else
                            {
                                memcpy(&tmp.x, xyz, 3 * sizeof(float));
                            }
                            pos.v = tmp.v;
                        }
                        else if (elements[declIdx].type == D3DDECLTYPE_FLOAT16_4)
                        {
                            ConvertFloat16ToFloat32(
                                &pos.x,
                                reinterpret_cast<unsigned short *>((*it)->GetVertexData() + v * (*it)->GetStride()), 3);
                        }
                        if (firstPos)
                        {
                            firstPos = false;
                            maxPos.x = pos.x;
                            maxPos.y = pos.y;
                            maxPos.z = pos.z;
                            minPos.v = maxPos.v;
                        }
                        else
                        {
                            minPos.v = _mm_min_ps(minPos.v, pos.v);
                            maxPos.v = _mm_max_ps(maxPos.v, pos.v);
                        }
                    }
                }
                else
                {
                    memcpy(extraBufs[elements[declIdx].stream - 1] + v * (*it)->GetStride(),
                           (*it)->GetVertexData() + v * (*it)->GetStride(), (*it)->GetStride());
                }
            }
        }
        else
        {
            indexIter = it;
        }
        ++declIdx;
    }

    Math::Vector4f sum;
    sum.v = _mm_add_ps(minPos.v, maxPos.v);
    float cx = static_cast<float>(sum.x * 0.5);
    float cy = static_cast<float>(sum.y * 0.5);
    float cz = static_cast<float>(sum.z * 0.5);
    Math::Vector4f center(cx, cy, cz);
    Math::Vector4f diff;
    diff.v = _mm_sub_ps(minPos.v, center.v);
    float radius = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);

    Math::Sphere sphere(center, radius);
    Math::AABB aabb;
    aabb.min.v = minPos.v;
    aabb.max.v = maxPos.v;
    meshChunk->SetBounds(&sphere, &aabb);

    VertexElement *grouped = GroupVertexElementsByStream(elements, numElements);
    meshChunk->vertexElements = grouped;

    if (hasIndices == true)
    {
        memcpy(indexData, (*indexIter)->GetVertexData(), (indexFormat != 0 ? 4 : 2) * indexCount);
    }

    unsigned int minIdx = 0xFFFFFFFF;
    unsigned int maxIdx = 0;
    if (indexFormat == 1)
    {
        FindIndexRange32(indexData, indexCount, minIdx, maxIdx);
    }
    else
    {
        FindIndexRange16(indexData, indexCount, minIdx, maxIdx);
    }
    meshChunk->minVertexIndex = minIdx;
    meshChunk->vertexCount = maxIdx - minIdx + 1;

    if (meshChunk->vertexData != 0)
    {
        delete[] meshChunk->vertexData;
    }
    meshChunk->vertexData = new char[vertexCount * vertexStride];
    memset(meshChunk->vertexData, 0, vertexCount * vertexStride);
    memcpy(meshChunk->vertexData, vertexData, meshChunk->storedVertexCount * meshChunk->vertexSize);

    if (meshChunk->indexData != 0)
    {
        delete[] meshChunk->indexData;
        meshChunk->indexData = 0;
    }
    if (hasIndices)
    {
        meshChunk->indexData = new char[(indexFormat != 0 ? 4 : 2) * indexCount];
        memset(meshChunk->indexData, 0, (indexFormat != 0 ? 4 : 2) * indexCount);
        memcpy(meshChunk->indexData, indexData, (indexFormat != 0 ? 4 : 2) * indexCount);
    }

    meshChunk->vertexByteOffset = vertexByteOffset;
    meshChunk->startIndex = startIndex;

    if (flatRef.file != 0)
    {
        WriteChunkHeader();
        WriteVertexDeclarators(grouped, streams.size());
        Math::Vector4f sp(sphere.center.x, sphere.center.y, sphere.center.z, sphere.radius);
        Math::Vector4f bmax(aabb.max.x, aabb.max.y, aabb.max.z, 1.0f);
        Math::Vector4f bmin(aabb.min.x, aabb.min.y, aabb.min.z, 1.0f);
        WriteBounds(bmin, bmax, sp);
    }

    unsigned __int64 chunkBytes = (indexFormat != 0 ? 4u : 2u) * indexCount;
    indexBytes = AlignedChunkBytes(chunkBytes);
    chunkBytes = meshChunk->vertexSize * vertexCount;
    vertexByteOffset += AlignedChunkBytes(chunkBytes);
    startIndex += indexCount;
}

// FUNCTION: 0x00582CD0
void GraphicsStructures::MeshBuilderXML2::DefineMeshTemplates()
{
    Gff4::Template decl(0x6c636564);
    AddField(decl, Gff4::FieldId::MeshVertexDeclaratorStream, 5);
    AddField(decl, Gff4::FieldId::MeshVertexDeclaratorOffset, 5);
    AddField(decl, Gff4::FieldId::MeshVertexDeclaratorDatatype, 4);
    AddField(decl, Gff4::FieldId::MeshVertexDeclaratorUsage, 4);
    AddField(decl, Gff4::FieldId::MeshVertexDeclaratorUsageIndex, 4);
    AddField(decl, Gff4::FieldId::MeshVertexDeclaratorMethod, 4);
    g_meshVertexDeclaratorTemplate = mesh.AddAlignedTemplate(&decl);

    Gff4::Template bnds(0x73646e62);
    AddField(bnds, Gff4::FieldId::MeshBoundsBoxMin, 0xc);
    AddField(bnds, Gff4::FieldId::MeshBoundsBoxMax, 0xc);
    AddField(bnds, Gff4::FieldId::MeshBoundsSphere, 0xc);
    g_meshChunkBoundsTemplate = mesh.AddAlignedTemplate(&bnds);

    Gff4::Template strm(0x6d727473);
    AddField(strm, Gff4::FieldId::MeshStreamVertexData, 0x80000000);
    AddField(strm, Gff4::FieldId::MeshStreamVertexSize, 4);
    AddField(strm, Gff4::FieldId::MeshStreamVertexCount, 4);
    AddField(strm, Gff4::FieldId::MeshStreamFrequency, 4);
    AddField(strm, Gff4::FieldId::MeshStreamLooping, 0);
    AddField(strm, Gff4::FieldId::MeshStreamInstanced, 0);
    s_additionalStreamTemplate = mesh.AddAlignedTemplate(&strm);

    Gff4::Template chnk(0x6b6e6863);
    AddField(chnk, Gff4::FieldId::Name, 0xe);
    AddField(chnk, Gff4::FieldId::MeshChunkVertexSize, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkVertexCount, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkIndexCount, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkPrimitiveType, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkIndexFormat, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkBaseVertexIndex, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkVertexOffset, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkMinIndex, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkVerticesReferenced, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkStartIndex, 4);
    AddField(chnk, Gff4::FieldId::MeshChunkBounds, g_meshChunkBoundsTemplate | 0x40000000);
    AddField(chnk, Gff4::FieldId::MeshChunkAdditionalStreams, s_additionalStreamTemplate | 0xc0000000);
    AddField(chnk, Gff4::FieldId::MeshChunkVertexDeclarator, g_meshVertexDeclaratorTemplate | 0xc0000000);
    AddField(chnk, Gff4::FieldId::MeshChunkInstancesCount, 4);
    g_meshChunkTemplate = mesh.AddAlignedTemplate(&chnk);

    Gff4::Template root(0x6873656d);
    AddField(root, Gff4::FieldId::Name, 0xe);
    AddField(root, Gff4::FieldId::MeshIndexFormat, 4);
    AddField(root, Gff4::FieldId::MeshChunks, g_meshChunkTemplate | 0xe0000000);
    AddField(root, Gff4::FieldId::MeshVertexData, 0x80000000);
    AddField(root, Gff4::FieldId::MeshInstancedStream, 0);
    AddField(root, Gff4::FieldId::MeshIndexData, 0x80000000);
    mesh.SetRootTemplate(&root);
}

// FUNCTION: 0x005831F0
GraphicsStructures::MeshBuilderXML2::MeshBuilderXML2(XMLParser2::IXMLParser *parser, Graphics::GraphicsDriver *device)
    : XMLParser2::XMLBuilderBase(parser), model(0), device(device), hasResult(false), builders(0), inMeta(false),
      chunkIndex(0), indexBytes(0), vertexByteOffset(0), startIndex(0), maxVertexCount(0), mesh(0x4853454d, 0x312e3056),
      chunkOffsets(0)
{
    DefineMeshTemplates();
}

// Built at startup (0x00ACFB40..0x00ACFD20; atexit destructors 0x00AD6040..0x00AD6130).
ECBase::ECString s_meshGffExtension(L".gff");
ECBase::ECString s_vertexDataTag(L"VertexData");
ECBase::ECString s_indexDataTag(L"IndexData");
ECBase::ECString s_indexFormatTag(L"IndexFormat");
ECBase::ECString s_nameTag(L"Name");
ECBase::ECString s_versionTag(L"Version");
ECBase::ECString s_mmdInternalsTag(L"MMDInternals");
ECBase::ECString s_meshGroupsTag(L"MeshGroups");
ECBase::ECString s_meshGroupTag(L"MeshGroup");
ECBase::ECString s_addlStreamsTag(L"AddlStreams");
ECBase::ECString s_addlVertexSizesTag(L"AddlVertexSizes");
ECBase::ECString s_addlElemCountsTag(L"AddlElemCounts");
ECBase::ECString s_addlFreqsTag(L"AddlFreqs");
ECBase::ECString s_addlLoopsTag(L"AddlLoops");
ECBase::ECString s_addlInstancedTag(L"AddlInstanced");
ECBase::ECString s_vertexDeclsTag(L"VertexDecls");

// FUNCTION: 0x00ACFB40 `dynamic initializer for 's_meshGffExtension''
// FUNCTION: 0x00AD6040 `dynamic atexit destructor for 's_meshGffExtension''
// FUNCTION: 0x00ACFB60 `dynamic initializer for 's_vertexDataTag''
// FUNCTION: 0x00AD6050 `dynamic atexit destructor for 's_vertexDataTag''
// FUNCTION: 0x00ACFB80 `dynamic initializer for 's_indexDataTag''
// FUNCTION: 0x00AD6060 `dynamic atexit destructor for 's_indexDataTag''
// FUNCTION: 0x00ACFBA0 `dynamic initializer for 's_indexFormatTag''
// FUNCTION: 0x00AD6070 `dynamic atexit destructor for 's_indexFormatTag''
// FUNCTION: 0x00ACFBC0 `dynamic initializer for 's_nameTag''
// FUNCTION: 0x00AD6080 `dynamic atexit destructor for 's_nameTag''
// FUNCTION: 0x00ACFBE0 `dynamic initializer for 's_versionTag''
// FUNCTION: 0x00AD6090 `dynamic atexit destructor for 's_versionTag''
// FUNCTION: 0x00ACFC00 `dynamic initializer for 's_mmdInternalsTag''
// FUNCTION: 0x00AD60A0 `dynamic atexit destructor for 's_mmdInternalsTag''
// FUNCTION: 0x00ACFC20 `dynamic initializer for 's_meshGroupsTag''
// FUNCTION: 0x00AD60B0 `dynamic atexit destructor for 's_meshGroupsTag''
// FUNCTION: 0x00ACFC40 `dynamic initializer for 's_meshGroupTag''
// FUNCTION: 0x00AD60C0 `dynamic atexit destructor for 's_meshGroupTag''
// FUNCTION: 0x00ACFC60 `dynamic initializer for 's_addlStreamsTag''
// FUNCTION: 0x00AD60D0 `dynamic atexit destructor for 's_addlStreamsTag''
// FUNCTION: 0x00ACFC80 `dynamic initializer for 's_addlVertexSizesTag''
// FUNCTION: 0x00AD60E0 `dynamic atexit destructor for 's_addlVertexSizesTag''
// FUNCTION: 0x00ACFCA0 `dynamic initializer for 's_addlElemCountsTag''
// FUNCTION: 0x00AD60F0 `dynamic atexit destructor for 's_addlElemCountsTag''
// FUNCTION: 0x00ACFCC0 `dynamic initializer for 's_addlFreqsTag''
// FUNCTION: 0x00AD6100 `dynamic atexit destructor for 's_addlFreqsTag''
// FUNCTION: 0x00ACFCE0 `dynamic initializer for 's_addlLoopsTag''
// FUNCTION: 0x00AD6110 `dynamic atexit destructor for 's_addlLoopsTag''
// FUNCTION: 0x00ACFD00 `dynamic initializer for 's_addlInstancedTag''
// FUNCTION: 0x00AD6120 `dynamic atexit destructor for 's_addlInstancedTag''
// FUNCTION: 0x00ACFD20 `dynamic initializer for 's_vertexDeclsTag''
// FUNCTION: 0x00AD6130 `dynamic atexit destructor for 's_vertexDeclsTag''

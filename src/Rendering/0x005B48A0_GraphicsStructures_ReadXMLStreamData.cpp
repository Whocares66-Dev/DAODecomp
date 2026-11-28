#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace std
{
template <class T> struct vector
{
    T *first;
    T *last;
    T *end;
    int pad;
};
struct wstring
{
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t *ptr;
    } bx;
    unsigned length;
    unsigned capacity;
    wstring();
    wstring(const wchar_t *s);
    wstring(const wstring &other);
    ~wstring();
    wstring &operator=(const wstring &other);
};
class ios_base
{
  public:
    int pad0[0x21];
    ~ios_base();
};

template <class T> struct char_traits;
template <class T> struct allocator;
template <class T, class Traits, class Allocator> class basic_stringstream : public ios_base
{
  public:
    basic_stringstream();
};
} // namespace std

namespace ECBase
{
struct ECString : std::wstring
{
    ECString(const wchar_t *s) : std::wstring(s)
    {
    }
    bool EqualsNoCase(const wchar_t *s);
};
} // namespace ECBase

extern ECBase::ECString g_emptyString;

class String
{
  public:
    long WideToLongSigned();
};

class WideStringStream : public std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >
{
  public:
    int pad84;
    void *ResetWideStringStream(std::wstring s);
};

class XML_Document_Node
{
  public:
    ECBase::ECString &GetAttribute(const ECBase::ECString &name, ECBase::ECString &defaultValue);
    std::wstring GetText();
};

class GraphicsStructures
{
  public:
    class StreamData
    {
      public:
        int kind;
        int semantic;
        int elementType;
        int indexType;
        int count;
        int primitiveType;
        unsigned char instance;
        unsigned char looping;
        unsigned char pad1A[2];
        int frequency;
        std::vector<unsigned short> indices;
        std::vector<void *> vec30;
        std::vector<float> points;
        std::wstring name50;
        StreamData();
        ~StreamData();
    };

    static int __cdecl ParseVertexSemantic(void *semanticName);
    static int __cdecl ParseVertexElementType(void *typeName);
    static int __cdecl ParsePrimitiveType(void *primitiveType);
    static int __cdecl ParseIndexType(void *indexType);
    void ReadIntListFromStream(void *stream, void *intVector);
    void ReadUShortListFromStream(void *stream, void *ushortVector);
    void ReadFloatListFromStream(void *stream, void *floatVector);

    StreamData *ReadXMLStreamData(XML_Document_Node *xmlNode);
};

// FUNCTION: 0x005B48A0
GraphicsStructures::StreamData *GraphicsStructures::ReadXMLStreamData(XML_Document_Node *xmlNode)
{
    struct ReadContext
    {
        __forceinline ReadContext(XML_Document_Node *source, GraphicsStructures *owner) : node(source), reader(owner)
        {
        }
        XML_Document_Node *node;
        GraphicsStructures *reader;
    } context(xmlNode, this);
    _ReadWriteBarrier();
    StreamData *data = new StreamData();
    if (data == 0)
    {
        return 0;
    }
    std::wstring attributeValue;
    if (context.node->GetAttribute(ECBase::ECString(L"Semantic"), g_emptyString).EqualsNoCase(L"Indices"))
    {
        data->kind = 1;
        data->indexType = ParseIndexType(&context.node->GetAttribute(ECBase::ECString(L"IndexType"), g_emptyString));
        data->count =
            ((String *)&context.node->GetAttribute(ECBase::ECString(L"IndexCount"), g_emptyString))->WideToLongSigned();
        attributeValue = context.node->GetAttribute(ECBase::ECString(L"PrimitiveType"), g_emptyString);
        if (attributeValue.length > 0)
        {
            data->primitiveType = ParsePrimitiveType(&attributeValue);
        }
        WideStringStream stream;
        stream.ResetWideStringStream(context.node->GetText());
        switch (data->indexType)
        {
        case 0:
            context.reader->ReadUShortListFromStream(&stream, &data->indices);
            break;
        case 1:
            context.reader->ReadIntListFromStream(&stream, &data->vec30);
            break;
        default:
            delete data;
            data = 0;
            break;
        }
    }
    else
    {
        data->kind = 2;
        data->semantic = ParseVertexSemantic(&context.node->GetAttribute(ECBase::ECString(L"Semantic"), g_emptyString));
        data->elementType =
            ParseVertexElementType(&context.node->GetAttribute(ECBase::ECString(L"Type"), g_emptyString));
        data->count = ((String *)&context.node->GetAttribute(ECBase::ECString(L"ElementCount"), g_emptyString))
                          ->WideToLongSigned();
        if (((String *)&context.node->GetAttribute(ECBase::ECString(L"Looping"), g_emptyString))->WideToLongSigned() !=
            0)
        {
            data->looping = 1;
        }
        if (((String *)&context.node->GetAttribute(ECBase::ECString(L"Instance"), g_emptyString))->WideToLongSigned() !=
            0)
        {
            data->instance = 1;
        }
        attributeValue = context.node->GetAttribute(ECBase::ECString(L"Frequency"), g_emptyString);
        if (attributeValue.length > 0)
        {
            data->frequency = ((String *)&attributeValue)->WideToLongSigned();
        }
        WideStringStream stream;
        stream.ResetWideStringStream(context.node->GetText());
        if ((unsigned)data->elementType <= 3)
        {
            context.reader->ReadFloatListFromStream(&stream, &data->points);
        }
        else
        {
            delete data;
            data = 0;
        }
    }
    data->name50 = context.node->GetText();
    return data;
}

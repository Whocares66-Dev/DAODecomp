// The original translation unit of the object 0x008169F0..0x00818490 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "Animation/AnimationTreeBuilder.h"
#include "Gff4/FlatRef.h"
#include <intrin.h>

template __declspec(noinline) void std::vector<Animation::AnimationTreeBuilder::Node>::resize(
    unsigned int, Animation::AnimationTreeBuilder::Node);

template __declspec(noinline) void std::vector<unsigned int>::resize(unsigned int);

// FUNCTION: 0x006285F0 ECBase::ECDynArray<unsigned int>::Back

namespace Animation
{

// FUNCTION: 0x008169F0
AnimationTreeBuilder::Node::Node(const Node &other) : name(other.name), text(other.text)
{
    startWeight = other.startWeight;
    playbackFlags = other.playbackFlags;
    firstChildIndex = other.firstChildIndex;
    childCount = other.childCount;
    parentIndex = other.parentIndex;
}

// FUNCTION: 0x00816AD0
inline AnimationTreeBuilder::Node::Node()
{
    startWeight = 0.0f;
    playbackFlags = 0;
    firstChildIndex = 0;
    childCount = 0;
    parentIndex = -1;
}

// FUNCTION: 0x00816BA0 ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::At

// FUNCTION: 0x00816DA0
void AnimationTreeBuilder::LinkParents()
{
    for (int i = 0; (unsigned int)i < nodesA.size(); ++i)
    {
        for (int j = 0; (unsigned int)j < nodesA[i].childCount; ++j)
        {
            nodesA[nodesA[i].firstChildIndex + j].parentIndex = i;
        }
    }
}

// FUNCTION: 0x00816FE0 ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::Back

// FUNCTION: 0x008170B0 ECBase::ECHashMap<unsigned int,unsigned int,ECBase::ECHashParams<unsigned int> >::Find

// FUNCTION: 0x00817120
void AnimationTreeBuilder::ParseAttributes(unsigned short **attrs)
{
    int i = 0;
    if (xmlElementKind == 4)
    {
        while (attrs[i] != 0)
        {
            if (wcscmp(L"Name", (const wchar_t *)attrs[i]) == 0)
                nodesB.Back().name.Assign((const wchar_t *)attrs[i + 1]);
            if (wcscmp(L"Animation", (const wchar_t *)attrs[i]) == 0)
                nodesB.Back().text.Assign((const wchar_t *)attrs[i + 1]);
            if (wcscmp(L"StartWeight", (const wchar_t *)attrs[i]) == 0)
                nodesB.Back().startWeight = (float)wcstod((const wchar_t *)attrs[i + 1], 0);
            if (wcscmp(L"NoLoop", (const wchar_t *)attrs[i]) == 0)
            {
                short first = (short)*attrs[i + 1];
                if (first == L'T' || first == L't')
                    nodesB.Back().playbackFlags |= 1;
            }
            i += 2;
        }
    }
    if (xmlElementKind == 2)
    {
        while (attrs[i] != 0)
        {
            if (wcscmp(L"Name", (const wchar_t *)attrs[i]) == 0)
                text.Assign((const wchar_t *)attrs[i + 1]);
            i += 2;
        }
    }
}

// FUNCTION: 0x008176F0
AnimationTreeBuilder::~AnimationTreeBuilder()
{
}

// FUNCTION: 0x00817960 std::vector<Animation::AnimationTreeBuilder::Node>::push_back

// FUNCTION: 0x00817A00 ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::ECDynArray

// FUNCTION: 0x00817A70 ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::Resize

// FUNCTION: 0x00817AA0
AnimationTreeBuilder::AnimationTreeBuilder(XMLParser2::IXMLParser *parser)
    : XMLBuilderBase(parser), nodesA(0), nodesB(0), nodeIndices(0)
{
    xmlElementKind = 1;
}

// FUNCTION: 0x00817B40
void AnimationTreeBuilder::StartElement(unsigned short *name, unsigned short **attrs)
{
    if (wcscmp((const wchar_t *)name, L"ModelAnimationTree") == 0)
    {
        xmlElementKind = 2;
        goto parse;
    }
    if (wcscmp((const wchar_t *)name, L"AnimationTree") == 0)
    {
        xmlElementKind = 3;
        goto parse;
    }
    if (wcscmp((const wchar_t *)name, L"AnimationNode") == 0)
    {
        ECBase::ECDynArray<Node> &nodes = nodesB;
        xmlElementKind = 4;
        int count = nodes.size();
        unsigned int idx = count;
        _ReadWriteBarrier();
        nodeIndices.push_back(idx);
        int count2 = nodes.size();
        nodes.Resize(count2 + 1);
        Node &back = nodes.Back();
        back.parentIndex = -1;
    }
parse:
    ParseAttributes(attrs);
}

// FUNCTION: 0x00817CA0
void AnimationTreeBuilder::EndElement(unsigned short *name)
{
    AnimationTreeBuilder *volatile self = this;
    if (wcscmp((const wchar_t *)name, L"ModelAnimationTree") != 0)
    {
        if (wcscmp((const wchar_t *)name, L"AnimationTree") == 0)
        {
            nodesA.push_back(nodesB.Back());
            nodesB.Resize(0);
        }
        else
        {
            if (wcscmp((const wchar_t *)name, L"AnimationNode") == 0)
            {
                unsigned int i = nodeIndices.Back();
                nodeIndices.resize(nodeIndices.size() - 1);
                ECBase::ECDynArray<Node> *a = &nodesA;
                unsigned int m = a->size();
                ECBase::ECDynArray<Node> *b = &self->nodesB;
                static_cast<Node *>(b->At(i))->firstChildIndex = m;
                while (b->InlineSize() - 1 > i)
                {
                    a->push_back(b->Back());
                    b->Resize(b->InlineSize() - 1);
                    ++(*b)[i].childCount;
                }
                if (static_cast<Node *>(b->At(i))->childCount == 0)
                    static_cast<Node *>(b->At(i))->firstChildIndex = 0;
            }
            return;
        }
    }
    xmlElementKind = 0;
}

static __forceinline void AddStructList(Gff4::Template &schema, unsigned int id, unsigned int index)
{
    schema.AddField(id, Gff4::FieldType(index | 0xc0000000u));
}

static __forceinline void WriteString(Gff4::FlatRef &ref, void *field, const wchar_t *const &value)
{
    if (field)
    {
        ref.SetOffsetField(field, ref.file->AddString(const_cast<const wchar_t **>(&value)));
    }
}

static __forceinline void SetStringField(Gff4::FlatRef &ref, unsigned int id, const ECBase::ECString &text)
{
    void *field = ref.GetTemplateView().FindFieldById(id);
    WriteString(ref, field, text.c_str());
}

static __forceinline Gff4::FlatRef GetStructListRef(Gff4::FlatFile *file, unsigned int offset)
{
    Gff4::FlatRef list;
    list.file = file;
    list.offset = offset;
    list.dataOffset = static_cast<unsigned short>(*file->refs.Find(offset));
    return list;
}

static __forceinline Gff4::FlatRef GetStructListElement(const Gff4::FlatRef &list, unsigned int i)
{
    Gff4::TemplateView view;
    unsigned int size = list.file->GetTemplateView(&view, list.dataOffset)->GetStructSize();
    Gff4::FlatRef element;
    element.Set(list.file, list.dataOffset, size * i + 4 + list.offset);
    return element;
}

// FUNCTION: 0x00817EB0
bool AnimationTreeBuilder::FillGff(Gff4::FlatFile *flatFile)
{
    Gff4::Template node(0);
    node.structSize = 0x1c;
    node.templateId = 0x65646f6e;
    node.AddField(0xfb8, Gff4::FieldType(14), 0);
    node.AddField(0xfb9, Gff4::FieldType(14), 4);
    node.AddField(0xfbb, Gff4::FieldType(4), 8);
    node.AddField(0xfba, Gff4::FieldType(8), 12);
    node.AddField(0xfbc, Gff4::FieldType(4), 16);
    node.AddField(0xfbd, Gff4::FieldType(4), 20);
    node.AddField(0xfbe, Gff4::FieldType(5), 24);
    unsigned int type = flatFile->AddSortedTemplate(&node);
    Gff4::Template tree(0x65657274);
    tree.AddField(0xfb6, Gff4::FieldType(14));
    AddStructList(tree, 0xfb5, type);
    flatFile->SetRootTemplate(&tree);
    Gff4::FlatRef root;
    flatFile->GetRootRef(&root);
    unsigned int arrayOffset = flatFile->AllocStructArray(type, nodesA.size(), 0);
    Gff4::FlatRef array = GetStructListRef(flatFile, arrayOffset);
    for (unsigned i = 0; i < nodesA.size(); ++i)
    {
        Node &n = nodesA[i];
        Gff4::FlatRef ref = GetStructListElement(array, i);
        SetStringField(ref, 0xfb8, n.name);
        SetStringField(ref, 0xfb9, n.text);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(0xfbb), &n.playbackFlags);
        ref.SetFloatField(ref.GetTemplateView().FindFieldById(0xfba), &n.startWeight);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(0xfbc), &n.firstChildIndex);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(0xfbd), &n.childCount);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(0xfbe), &n.parentIndex);
    }
    root.SetOffsetField(root.GetTemplateView().FindFieldById(0xfb5), arrayOffset);
    SetStringField(root, 0xfb6, text);
    return true;
}

// FUNCTION: 0x008183A0
bool AnimationTreeBuilder::WriteGff(Gff4::ImageHeader **outData, unsigned int *outSize, unsigned int platform)
{
    Gff4::FlatFile file(0x54424e41, 0x302e3156);
    unsigned char *local_c0;
    FillGff(&file);
    file.BuildImage(platform, &local_c0, (int *)outSize);
    Gff4::ImageHeader *dst = static_cast<Gff4::ImageHeader *>(::operator new(*outSize));
    *outData = dst;
    memcpy(dst, local_c0, *outSize);
    return true;
}

} // namespace Animation

// FUNCTION: 0x00AD3670 `dynamic initializer for 'ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::s_default''

// FUNCTION: 0x00AD89A0 `dynamic atexit destructor for 'ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::s_default''

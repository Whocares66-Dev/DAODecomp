// The original translation unit of the object 0x008169F0..0x00818490 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"
#include "Animation/AnimationTreeBuilder.h"
#include "Gff4/FlatListRef.h"
#include "Gff4/FlatRef.h"
#include "dao_vc8_intrin.h"

template __declspec(noinline) void std::vector<Animation::AnimationTreeBuilder::Node>::resize(
    unsigned int, Animation::AnimationTreeBuilder::Node);

extern template void std::vector<unsigned int>::resize(unsigned int);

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

// FUNCTION: 0x00816A70 std::_Copy_opt<Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*,std::forward_iterator_tag>

// FUNCTION: 0x00816AD0
inline AnimationTreeBuilder::Node::Node()
{
    startWeight = 0.0f;
    playbackFlags = 0;
    firstChildIndex = 0;
    childCount = 0;
    parentIndex = -1;
}

// FUNCTION: 0x00816B40 std::_Copy_backward_opt<Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*,std::forward_iterator_tag>

// FUNCTION: 0x00816BA0 ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::At

// FUNCTION: 0x00816BE0 std::_Fill<Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node>

// FUNCTION: 0x00816C40 std::_Copy_backward_opt<Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*>

// FUNCTION: 0x00816CA0 stdext::unchecked_copy<Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*>

// FUNCTION: 0x00816D00 std::_Uninit_copy<Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*,std::allocator<Animation::AnimationTreeBuilder::Node> >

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

// FUNCTION: 0x00816EA0 stdext::_Unchecked_move_backward<Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*>

// FUNCTION: 0x00816ED0 std::_Uninit_fill_n<Animation::AnimationTreeBuilder::Node*,unsigned int,Animation::AnimationTreeBuilder::Node,std::allocator<Animation::AnimationTreeBuilder::Node> >

// FUNCTION: 0x00816F70 std::_Destroy_range<Animation::AnimationTreeBuilder::Node,std::allocator<Animation::AnimationTreeBuilder::Node> >

// FUNCTION: 0x00816FE0 ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::Back

// FUNCTION: 0x00817050 std::vector<Animation::AnimationTreeBuilder::Node>::_Ufill

// FUNCTION: 0x00817090 std::vector<Animation::AnimationTreeBuilder::Node>::_Destroy

// FUNCTION: 0x008170B0 ECBase::ECHashMap<unsigned int,unsigned int,ECBase::ECHashParams<unsigned int> >::Find

// FUNCTION: 0x00817120
void AnimationTreeBuilder::ParseAttributes(const wchar_t **attrs)
{
    int i = 0;
    if (xmlElementKind == 4)
    {
        while (attrs[i] != 0)
        {
            if (wcscmp(L"Name", attrs[i]) == 0)
                nodesB.Back().name.Assign(attrs[i + 1]);
            if (wcscmp(L"Animation", attrs[i]) == 0)
                nodesB.Back().text.Assign(attrs[i + 1]);
            if (wcscmp(L"StartWeight", attrs[i]) == 0)
                nodesB.Back().startWeight = (float)wcstod(attrs[i + 1], 0);
            if (wcscmp(L"NoLoop", attrs[i]) == 0)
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
            if (wcscmp(L"Name", attrs[i]) == 0)
                text.Assign(attrs[i + 1]);
            i += 2;
        }
    }
}

// FUNCTION: 0x00817310 std::vector<Animation::AnimationTreeBuilder::Node>::erase

// FUNCTION: 0x00817370 std::vector<Animation::AnimationTreeBuilder::Node>::_Umove<Animation::AnimationTreeBuilder::Node*>

// FUNCTION: 0x008173A0 ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::~ECDynArray

// FUNCTION: 0x008173E0 std::vector<Animation::AnimationTreeBuilder::Node>::_Insert_n

// FUNCTION: 0x008176F0
AnimationTreeBuilder::~AnimationTreeBuilder()
{
}

// FUNCTION: 0x00817770 std::vector<Animation::AnimationTreeBuilder::Node>::resize

// FUNCTION: 0x00817890 std::vector<Animation::AnimationTreeBuilder::Node>::insert

// FUNCTION: 0x00817940 Animation::AnimationTreeBuilder::`scalar deleting destructor'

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
void AnimationTreeBuilder::StartElement(const wchar_t *name, const wchar_t **attrs)
{
    if (wcscmp(name, L"ModelAnimationTree") == 0)
    {
        xmlElementKind = 2;
        goto parse;
    }
    if (wcscmp(name, L"AnimationTree") == 0)
    {
        xmlElementKind = 3;
        goto parse;
    }
    if (wcscmp(name, L"AnimationNode") == 0)
    {
        ECBase::ECDynArray<Node> &nodes = nodesB;
        xmlElementKind = 4;
        int count = nodes.size();
        unsigned int idx = count;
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
void AnimationTreeBuilder::EndElement(const wchar_t *name)
{
    AnimationTreeBuilder *self = this;
    if (wcscmp(name, L"ModelAnimationTree") != 0)
    {
        if (wcscmp(name, L"AnimationTree") == 0)
        {
            nodesA.push_back(nodesB.Back());
            nodesB.Resize(0);
        }
        else
        {
            if (wcscmp(name, L"AnimationNode") == 0)
            {
                unsigned int i = nodeIndices.Back();
                nodeIndices.resize(nodeIndices.size() - 1);
                ECBase::ECDynArray<Node> *a = &nodesA;
                unsigned int m = a->size();
                ECBase::ECDynArray<Node> *b = &self->nodesB;
                b->At(i)->firstChildIndex = m;
                while (b->InlineSize() - 1 > i)
                {
                    a->push_back(b->Back());
                    b->Resize(b->InlineSize() - 1);
                    ++(*b)[i].childCount;
                }
                if (b->At(i)->childCount == 0)
                    b->At(i)->firstChildIndex = 0;
            }
            return;
        }
    }
    xmlElementKind = 0;
}

static inline void WriteString(Gff4::FlatRef &ref, Gff4::Field *field, const wchar_t *const &value)
{
    if (field)
    {
        ref.SetOffsetField(field, ref.file->AddString(&value));
    }
}

static inline void SetStringField(Gff4::FlatRef &ref, unsigned int id, const ECBase::ECString &text)
{
    Gff4::Field *field = ref.GetTemplateView().FindFieldById(id);
    WriteString(ref, field, text.c_str());
}

static inline Gff4::FlatListRef GetStructListRef(Gff4::FlatFile *file, unsigned int offset)
{
    Gff4::FlatListRef list;
    list.file = file;
    list.offset = offset;
    list.index = static_cast<unsigned short>(*file->refs.Find(offset));
    return list;
}

// FUNCTION: 0x00817EB0
bool AnimationTreeBuilder::FillGff(Gff4::FlatFile *flatFile)
{
    Gff4::Template node(0);
    node.structSize = 0x1c;
    node.templateId = 0x65646f6e;
    node.AddField(Gff4::FieldId::AnimationTreeNodeName, Gff4::FieldType(Gff4::kFieldTypeString), 0);
    node.AddField(Gff4::FieldId::AnimationTreeNodeFile, Gff4::FieldType(Gff4::kFieldTypeString), 4);
    node.AddField(Gff4::FieldId::AnimationTreeNodeFlags, Gff4::FieldType(Gff4::kFieldTypeUint32), 8);
    node.AddField(Gff4::FieldId::AnimationTreeNodeWeight, Gff4::FieldType(Gff4::kFieldTypeFloat32), 12);
    node.AddField(Gff4::FieldId::AnimationTreeNodeFirstChild, Gff4::FieldType(Gff4::kFieldTypeUint32), 16);
    node.AddField(Gff4::FieldId::AnimationTreeNodeNumChildren, Gff4::FieldType(Gff4::kFieldTypeUint32), 20);
    node.AddField(Gff4::FieldId::AnimationTreeNodeParent, Gff4::FieldType(Gff4::kFieldTypeSint32), 24);
    unsigned int type = flatFile->AddSortedTemplate(node);
    Gff4::Template tree(0x65657274);
    tree.AddField(Gff4::FieldId::AnimationTreeName, Gff4::FieldType(Gff4::kFieldTypeString));
    AddField(tree, Gff4::FieldId::AnimationTree, type | 0xc0000000u);
    flatFile->SetRootTemplate(&tree);
    Gff4::FlatRef root;
    flatFile->GetRootRef(&root);
    unsigned int arrayOffset = flatFile->AllocStructArray(type, nodesA.size(), 0);
    Gff4::FlatListRef array = GetStructListRef(flatFile, arrayOffset);
    for (unsigned i = 0; i < nodesA.size(); ++i)
    {
        Node &n = nodesA[i];
        Gff4::FlatRef ref;
        Gff4::TemplateView view;
        array.GetElement(ref, i, view);
        SetStringField(ref, Gff4::FieldId::AnimationTreeNodeName, n.name);
        SetStringField(ref, Gff4::FieldId::AnimationTreeNodeFile, n.text);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationTreeNodeFlags), &n.playbackFlags);
        ref.SetFloatField(ref.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationTreeNodeWeight), &n.startWeight);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationTreeNodeFirstChild),
                          &n.firstChildIndex);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationTreeNodeNumChildren),
                          &n.childCount);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationTreeNodeParent), &n.parentIndex);
    }
    root.SetOffsetField(root.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationTree), arrayOffset);
    SetStringField(root, Gff4::FieldId::AnimationTreeName, text);
    return true;
}

// FUNCTION: 0x008183A0
bool AnimationTreeBuilder::WriteGff(void **outData, int *outSize, unsigned int platform)
{
    Gff4::FlatFile file(0x54424e41, 0x302e3156);
    unsigned char *image;
    FillGff(&file);
    file.BuildImage(platform, &image, outSize);
    void *dst = ::operator new(*outSize);
    *outData = dst;
    memcpy(dst, image, *outSize);
    return true;
}

} // namespace Animation

// FUNCTION: 0x00AD3670 `dynamic initializer for 'ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::s_default''

// FUNCTION: 0x00AD89A0 `dynamic atexit destructor for 'ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::s_default''

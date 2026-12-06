// The original translation unit of the object 0x008169F0..0x00818680 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "Animation/AnimationTreeBuilder.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <intrin.h>

template __declspec(noinline) void std::vector<Animation::AnimationTreeBuilder::Node>::resize(
    unsigned int, Animation::AnimationTreeBuilder::Node);

template __declspec(noinline) std::vector<Animation::AnimationTreeBuilder::Node>::~vector();

template __declspec(noinline) void std::vector<unsigned int>::resize(unsigned int);

// NodeVector::PushBack inlines the VC8 implementation.
template __forceinline void std::vector<Animation::AnimationTreeBuilder::Node>::push_back(
    const Animation::AnimationTreeBuilder::Node &);

#include "Animation/KeyTrack.h"

typedef Animation::Animation AnimationController;

extern "C" void *memcpy(void *dst, const void *src, size_t count);

__forceinline float FastRecip(float x)
{
    float rc;
    _mm_store_ss(&rc, _mm_rcp_ss(_mm_load_ss(&x)));
    rc = (float)(rc * (2.0 - rc * x));
    return rc;
}

#include "Animation/ModelAnimationNode.h"
#include <xmmintrin.h>
#include "Quaternion.h"

namespace Animation
{
void __cdecl DecodeRotation32(unsigned int packed, float *out);

void __cdecl DecodeRotation48(unsigned short *packed, float *out);

void __cdecl DecodeRotation64(unsigned __int64 packed, float *out);

typedef Animation::KeyTrack KeyTrack;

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

// FUNCTION: 0x00AD3670 `dynamic initializer for 'Animation::AnimationTreeBuilder::NodeVector::s_default''
// FUNCTION: 0x00AD89A0 `dynamic atexit destructor for 'Animation::AnimationTreeBuilder::NodeVector::s_default''
AnimationTreeBuilder::Node AnimationTreeBuilder::NodeVector::s_default;

// FUNCTION: 0x00816BA0
AnimationTreeBuilder::Node *AnimationTreeBuilder::NodeVector::At(unsigned int i)
{
    if (i < size())
        return &(*this)[i];
    return &s_default;
}

// FUNCTION: 0x00816DA0
void AnimationTreeBuilder::LinkParents()
{
    for (int i = 0; (unsigned int)i < nodesA.size(); ++i)
    {
        for (int j = 0; (unsigned int)j < nodesA.AtOrDefault(i).childCount; ++j)
        {
            nodesA.AtOrDefault(nodesA.AtOrDefault(i).firstChildIndex + j).parentIndex = i;
        }
    }
}

// FUNCTION: 0x00816FE0
AnimationTreeBuilder::Node *AnimationTreeBuilder::NodeVector::Back()
{
    if (size() != 0)
        return &back();
    return &s_default;
}

// FUNCTION: 0x00817120
void AnimationTreeBuilder::ParseAttributes(unsigned short **attrs)
{
    int i = 0;
    if (xmlElementKind == 4)
    {
        while (attrs[i] != 0)
        {
            if (wcscmp(L"Name", (const wchar_t *)attrs[i]) == 0)
                nodesB.Back()->name.Assign((const wchar_t *)attrs[i + 1]);
            if (wcscmp(L"Animation", (const wchar_t *)attrs[i]) == 0)
                nodesB.Back()->text.Assign((const wchar_t *)attrs[i + 1]);
            if (wcscmp(L"StartWeight", (const wchar_t *)attrs[i]) == 0)
                nodesB.Back()->startWeight = (float)wcstod((const wchar_t *)attrs[i + 1], 0);
            if (wcscmp(L"NoLoop", (const wchar_t *)attrs[i]) == 0)
            {
                short first = (short)*attrs[i + 1];
                if (first == L'T' || first == L't')
                    nodesB.Back()->playbackFlags |= 1;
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

// FUNCTION: 0x00817960
void AnimationTreeBuilder::NodeVector::PushBack(const Node &node)
{
    push_back(node);
}

// FUNCTION: 0x00817A00
AnimationTreeBuilder::NodeVector::NodeVector(unsigned int count)
{
    if (count > 0)
        resize(count, Node());
}

// FUNCTION: 0x00817A70
void AnimationTreeBuilder::NodeVector::Resize(unsigned int count)
{
    resize(count, Node());
}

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
        NodeVector &nodes = nodesB;
        xmlElementKind = 4;
        int count = nodes.Count();
        unsigned int idx = count;
        _ReadWriteBarrier();
        nodeIndices.push_back(idx);
        int count2 = nodes.Count();
        nodes.Resize(count2 + 1);
        Node *back = nodes.Back();
        back->parentIndex = -1;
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
            nodesA.PushBack(*nodesB.Back());
            nodesB.Resize(0);
        }
        else
        {
            if (wcscmp((const wchar_t *)name, L"AnimationNode") == 0)
            {
                unsigned int i = nodeIndices.Back();
                nodeIndices.resize(nodeIndices.size() - 1);
                NodeVector *a = &nodesA;
                unsigned int m = a->size();
                NodeVector *b = &self->nodesB;
                b->At(i)->firstChildIndex = m;
                while (b->Count() - 1 > i)
                {
                    a->PushBack(*b->Back());
                    b->Resize(b->Count() - 1);
                    ++b->AtOrDefault(i).childCount;
                }
                if (b->At(i)->childCount == 0)
                    b->At(i)->firstChildIndex = 0;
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
        Node &n = nodesA.AtOrDefault(i);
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
bool AnimationTreeBuilder::WriteGff(void **outData, unsigned int *outSize, unsigned int platform)
{
    Gff4::FlatFile file(0x54424e41, 0x302e3156);
    unsigned char *local_c0;
    FillGff(&file);
    file.BuildImage(platform, &local_c0, (int *)outSize);
    void *dst = ::operator new(*outSize);
    *outData = dst;
    memcpy(dst, local_c0, *outSize);
    return true;
}

} // namespace Animation

// From src/Animation/0x00818490_Animation_KeyTrack_FindKeyPair.cpp
// FUNCTION: 0x00818490
void AnimationController::KeyTrack::FindKeyPair(void *key0, void *key1, float *blend, unsigned short time,
                                                unsigned short *cache)
{
    unsigned short idx = *cache;
    unsigned short *p7 = Key(idx);
    unsigned short *p5 = Key((idx + 1) % (unsigned int)count);
    int sd = (int)time - (int)*p7;
    if ((0x7fff < abs(sd)) ^ (sd < 0))
    {
        if (time > *p7)
        {
            idx = (unsigned short)(count - 1);
            p5 = p7;
            p7 = Key(idx);
        }
        while (idx > 0 && *p7 > time)
        {
            --idx;
            p5 = p7;
            p7 = Key(idx);
        }
    }
    else
    {
        if (time < *p7)
        {
            p5 = p7;
            p7 = (unsigned short *)data;
            idx = 0;
        }
        while ((int)(idx + 1) < count && *p7 < time)
        {
            ++idx;
            p5 = p7;
            p7 = Key(idx);
        }
    }
    float b = (float)((int)time - (int)*p5) * FastRecip((float)((int)*p7 - (int)*p5));
    memcpy(key0, p5 + 1, stride - 2);
    memcpy(key1, p7 + 1, stride - 2);
    *blend = b;
    *cache = idx;
}

// FUNCTION: 0x00818630
void *Animation::ModelAnimationNode::GetKeys()
{
    return &keyTrack;
}

// From
// src/Animation/0x00818640_Animation_ModelAnimationNode_GetMemoryFootprint.cpp
// FUNCTION: 0x00818640
void Animation::ModelAnimationNode::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x20;
    *bytes = *bytes + wcslen(name) * 2;
}

// FUNCTION: 0x006285F0 ECBase::ECDynArray<unsigned int>::Back

// FUNCTION: 0x008170B0 ECBase::ECHashMap<unsigned int,unsigned int,ECBase::ECHashParams<unsigned int> >::Find

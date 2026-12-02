// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRectPacker.h"

// FUNCTION: 0x009E2740 GRectPacker::cmpRects
// FUNCTION: 0x009E2760 GPodBVector<GRectPacker::PackType,4>::allocateBlock
// FUNCTION: 0x009E27D0 GPodBVector<GRectPacker::NodeType,8>::allocateBlock
// FUNCTION: 0x009E2840 GAlg::QuickSort<GPodBVector<GRectPacker::RectType,8>,bool (__cdecl*)(GRectPacker::RectType const &,GRectPacker::RectType const &)>

// FUNCTION: 0x009E2DA0
GRectPacker::GRectPacker() : Width(1024), Height(1024)
{
}

// FUNCTION: 0x009E2E10
void GRectPacker::splitSpace(unsigned nodeIdx, const RectType &rect)
{
    NodeType &node = PackTree[nodeIdx];
    NodeType node1 = node;
    NodeType node2 = node;

    node1.x += rect.x;
    node1.Height = rect.y;
    node1.Width -= rect.x;
    node2.y += rect.y;
    node2.Height -= rect.y;

    PackTree.add(node1);
    PackTree.add(node2);

    node.Width = rect.x;
    node.Height = rect.y;
    node.Id = rect.Id;
    node.Node1 = PackTree.size() - 2;
    node.Node2 = PackTree.size() - 1;
}

// FUNCTION: 0x009E2F20
void GRectPacker::emitPacked()
{
    unsigned i;
    RectType rect;
    for (i = 0; i < PackTree.size(); ++i)
    {
        const NodeType &node = PackTree[i];
        if (node.Id != ~0U)
        {
            rect.x = node.x;
            rect.y = node.y;
            rect.Id = node.Id;
            PackedRects.add(rect);
        }
    }
}

// FUNCTION: 0x009E2FD0
void GRectPacker::packRects(unsigned nodeIdx, unsigned start)
{
    unsigned i;
    const NodeType &node = PackTree[nodeIdx];
    if (node.Width >= MinWidth && node.Height >= MinHeight)
    {
        for (i = start; i < SrcRects.size(); ++i)
        {
            RectType &rect = SrcRects[i];
            if ((rect.Id & Packed) == 0)
            {
                if (rect.x <= node.Width && rect.y <= node.Height)
                {
                    splitSpace(nodeIdx, rect);
                    rect.Id |= Packed;
                    ++NumPacked;
                    packRects(node.Node1, i);
                    packRects(node.Node2, i);
                    return;
                }
            }
        }
    }
}

// FUNCTION: 0x009E30C0
void GRectPacker::Pack()
{
    PackedRects.removeAll();
    Packs.removeAll();
    PackTree.removeAll();
    if (SrcRects.size() == 0)
        return;
    GAlg::QuickSort(SrcRects, cmpRects);

    MinWidth = SrcRects[SrcRects.size() - 1].x;
    MinHeight = SrcRects[SrcRects.size() - 1].y;
    NumPacked = 0;

    do
    {
        unsigned prevPacked = NumPacked;
        PackTree.removeAll();
        NodeType rootNode;
        rootNode.x = 0;
        rootNode.y = 0;
        rootNode.Width = Width;
        rootNode.Height = Height;
        rootNode.Id = ~0U;
        rootNode.Node1 = ~0U;
        rootNode.Node2 = ~0U;
        PackTree.add(rootNode);
        packRects(0, 0);
        if (NumPacked > prevPacked)
        {
            PackType pack;
            pack.StartRect = PackedRects.size();
            emitPacked();
            pack.NumRects = PackedRects.size() - pack.StartRect;
            Packs.add(pack);
        }
    } while (NumPacked < SrcRects.size());
}

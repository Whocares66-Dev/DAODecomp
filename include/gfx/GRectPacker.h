#ifndef INC_GRectPacker_H
#define INC_GRectPacker_H

#include "GContainers.h"

class GRectPacker
{
    enum
    {
        Packed = 0x80000000U
    };

  public:
    struct RectType
    {
        unsigned x, y, Id;
    };

    struct PackType
    {
        unsigned StartRect;
        unsigned NumRects;
    };

    GRectPacker();

    void SetWidth(unsigned wArg)
    {
        Width = wArg;
    }
    void SetHeight(unsigned hArg)
    {
        Height = hArg;
    }
    unsigned GetWidth() const
    {
        return Width;
    }
    unsigned GetHeight() const
    {
        return Height;
    }

    void RemoveAll()
    {
        SrcRects.removeAll();
        PackedRects.removeAll();
        Packs.removeAll();
        PackTree.removeAll();
        Failed.removeAll();
    }

    void AddRect(unsigned wArg, unsigned hArg, unsigned idArg)
    {
        if (wArg && hArg && wArg <= Width && hArg <= Height)
        {
            RectType rVar;
            rVar.x = wArg;
            rVar.y = hArg;
            rVar.Id = idArg;
            SrcRects.add(rVar);
        }
        else
        {
            Failed.add(idArg);
        }
    }

    void Pack();

    unsigned GetNumPacks() const
    {
        return Packs.size();
    }
    const PackType &GetPack(unsigned ackIdxArg) const
    {
        return Packs[ackIdxArg];
    }
    const RectType &GetRect(const PackType &ackArg, unsigned rectIdxArg) const
    {
        return PackedRects[ackArg.StartRect + rectIdxArg];
    }
    unsigned GetNumFailed() const
    {
        return Failed.size();
    }
    unsigned GetFailed(unsigned idxArg) const
    {
        return Failed[idxArg];
    }

  private:
    struct NodeType
    {
        unsigned x, y, Width, Height, Id, Node1, Node2;
    };

    static bool cmpRects(const RectType &aArg, const RectType &bArg)
    {
        if (bArg.y != aArg.y)
            return bArg.y < aArg.y;
        return bArg.x < aArg.x;
    }
    void packRects(unsigned nodeIdx, unsigned start);
    void splitSpace(unsigned nodeIdx, const RectType &rect);
    void emitPacked();

    unsigned Width;
    unsigned Height;
    unsigned NumPacked;
    unsigned MinWidth;
    unsigned MinHeight;
    GPodBVector<RectType, 8> SrcRects;
    GPodBVector<RectType, 8> PackedRects;
    GPodBVector<PackType, 4> Packs;
    GPodBVector<NodeType, 8> PackTree;
    GPodBVector<unsigned> Failed;
};

#endif

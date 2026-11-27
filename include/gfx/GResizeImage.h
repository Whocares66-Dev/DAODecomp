#ifndef INC_GResizeImage_H
#define INC_GResizeImage_H

#include "GContainers.h"

class GLinearInterpolator
{
public:
    GLinearInterpolator() {}
    GLinearInterpolator(int y1, int y2, int count) :
        Cnt(count),
        Lft((y2 - y1) / count),
        Rem((y2 - y1) % count),
        m_y(y1)
    {
        Mod = Rem;
        if (Mod <= 0)
        {
            Mod += count;
            Rem += count;
            Lft--;
        }
        Mod -= count;
    }

    void operator++()
    {
        Mod += Rem;
        m_y += Lft;
        if (Mod > 0)
        {
            Mod -= Cnt;
            m_y++;
        }
    }

    int y() const { return m_y; }

private:
    int Cnt;
    int Lft;
    int Rem;
    int Mod;
    int m_y;
};

enum GImageFilterConstants
{
    GImgSubpixelShift   = 8,
    GImgSubpixelShift2  = GImgSubpixelShift * 2,
    GImgSubpixelScale   = 1 << GImgSubpixelShift,
    GImgSubpixelMask    = GImgSubpixelScale - 1,
    GImgSubpixelOffset  = GImgSubpixelScale / 2,
    GImgSubpixelInitial = GImgSubpixelScale * GImgSubpixelScale / 2,

    GImgFilterShift = 14,
    GImgFilterScale = 1 << GImgFilterShift,
    GImgFilterMask  = GImgFilterScale - 1,

    GImgMaxFilterRadius = 8
};

#endif

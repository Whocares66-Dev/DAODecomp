// libjpeg jquant2.c: update_box shrinks a box to the bounding box of the
// nonzero histogram cells.
typedef unsigned short histcell;
typedef histcell hist1d[32];
typedef hist1d *hist2d;
typedef hist2d *hist3d;

struct box
{
    int c0min, c0max;
    int c1min, c1max;
    int c2min, c2max;
    int volume;
    long colorcount;
};
typedef box *boxptr;

struct my_cquantizer
{
    int pad00[6];
    hist3d histogram;
};
struct jpeg_decompress_struct
{
    int pad00[106];
    my_cquantizer *cquantize;
};
typedef jpeg_decompress_struct *j_decompress_ptr;

// From src/ThirdParty_libjpeg/0x00A012F0_update_box.cpp
// FUNCTION: 0x00A012F0
static void update_box(j_decompress_ptr cinfo, boxptr boxp)
{
    hist3d histogram = cinfo->cquantize->histogram;
    histcell *histp;
    int c0, c1, c2;
    int c0min, c0max, c1min, c1max, c2min, c2max;
    int dist0, dist1, dist2;
    long ccount;

    c0min = boxp->c0min;
    c0max = boxp->c0max;
    c1min = boxp->c1min;
    c1max = boxp->c1max;
    c2min = boxp->c2min;
    c2max = boxp->c2max;

    if (c0max > c0min)
        for (c0 = c0min; c0 <= c0max; c0++)
            for (c1 = c1min; c1 <= c1max; c1++)
            {
                histp = &histogram[c0][c1][c2min];
                for (c2 = c2min; c2 <= c2max; c2++)
                    if (*histp++ != 0)
                    {
                        boxp->c0min = c0min = c0;
                        goto have_c0min;
                    }
            }
have_c0min:
    if (c0max > c0min)
        for (c0 = c0max; c0 >= c0min; c0--)
            for (c1 = c1min; c1 <= c1max; c1++)
            {
                histp = &histogram[c0][c1][c2min];
                for (c2 = c2min; c2 <= c2max; c2++)
                    if (*histp++ != 0)
                    {
                        boxp->c0max = c0max = c0;
                        goto have_c0max;
                    }
            }
have_c0max:
    if (c1max > c1min)
        for (c1 = c1min; c1 <= c1max; c1++)
            for (c0 = c0min; c0 <= c0max; c0++)
            {
                histp = &histogram[c0][c1][c2min];
                for (c2 = c2min; c2 <= c2max; c2++)
                    if (*histp++ != 0)
                    {
                        boxp->c1min = c1min = c1;
                        goto have_c1min;
                    }
            }
have_c1min:
    if (c1max > c1min)
        for (c1 = c1max; c1 >= c1min; c1--)
            for (c0 = c0min; c0 <= c0max; c0++)
            {
                histp = &histogram[c0][c1][c2min];
                for (c2 = c2min; c2 <= c2max; c2++)
                    if (*histp++ != 0)
                    {
                        boxp->c1max = c1max = c1;
                        goto have_c1max;
                    }
            }
have_c1max:
    if (c2max > c2min)
        for (c2 = c2min; c2 <= c2max; c2++)
            for (c0 = c0min; c0 <= c0max; c0++)
            {
                histp = &histogram[c0][c1min][c2];
                for (c1 = c1min; c1 <= c1max; c1++, histp += 32)
                    if (*histp != 0)
                    {
                        boxp->c2min = c2min = c2;
                        goto have_c2min;
                    }
            }
have_c2min:
    if (c2max > c2min)
        for (c2 = c2max; c2 >= c2min; c2--)
            for (c0 = c0min; c0 <= c0max; c0++)
            {
                histp = &histogram[c0][c1min][c2];
                for (c1 = c1min; c1 <= c1max; c1++, histp += 32)
                    if (*histp != 0)
                    {
                        boxp->c2max = c2max = c2;
                        goto have_c2max;
                    }
            }
have_c2max:
    dist0 = ((c0max - c0min) << 3) * 2;
    dist1 = ((c1max - c1min) << 2) * 3;
    dist2 = ((c2max - c2min) << 3) * 1;
    boxp->volume = dist0 * dist0 + dist1 * dist1 + dist2 * dist2;

    ccount = 0;
    for (c0 = c0min; c0 <= c0max; c0++)
        for (c1 = c1min; c1 <= c1max; c1++)
        {
            histp = &histogram[c0][c1][c2min];
            for (c2 = c2min; c2 <= c2max; c2++, histp++)
                if (*histp != 0)
                    ccount++;
        }
    boxp->colorcount = ccount;
}

// Caller in the same unit (stands for median_cut) so the compiler may use its
// register convention.
void update_box_caller(j_decompress_ptr cinfo, boxptr boxp)
{
    update_box(cinfo, boxp);
    update_box(cinfo, boxp + 1);
}

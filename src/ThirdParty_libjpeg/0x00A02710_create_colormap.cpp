// libjpeg jquant1.c: create_colormap builds the fixed colormap for one-pass
// quantization.
struct jpeg_decompress_struct;
struct jpeg_error_mgr
{
    void (*error_exit)(jpeg_decompress_struct *);
    void (*emit_message)(jpeg_decompress_struct *, int);
    int pad08[3];
    int msg_code;
    int msg_parm[8];
};
struct jpeg_memory_mgr
{
    void *pad00[2];
    unsigned char **(*alloc_sarray)(jpeg_decompress_struct *, int, unsigned int, unsigned int);
};
struct my_cquantizer
{
    int pad00[4];
    unsigned char **sv_colormap;
    int sv_actual;
    int pad18[2];
    int Ncolors[4];
};
struct jpeg_decompress_struct
{
    jpeg_error_mgr *err;
    jpeg_memory_mgr *mem;
    int pad08[23];
    int out_color_components;
    int pad68[80];
    my_cquantizer *cquantize;
};

int select_ncolors(jpeg_decompress_struct *cinfo, int Ncolors[]);

static int output_value(jpeg_decompress_struct *cinfo, int ci, int j, int maxj)
{
    return (int)(((long)j * 255 + maxj / 2) / maxj);
}

// FUNCTION: 0x00A02710
void create_colormap(jpeg_decompress_struct *cinfo)
{
    my_cquantizer *cquantize = cinfo->cquantize;
    unsigned char **colormap;
    int total_colors;
    int i, j, k, nci, blksize, blkdist, val, ptr;

    total_colors = select_ncolors(cinfo, cquantize->Ncolors);
    if (cinfo->out_color_components == 3)
    {
        int *mp = cinfo->err->msg_parm;
        mp[0] = total_colors;
        mp[1] = cquantize->Ncolors[0];
        mp[2] = cquantize->Ncolors[1];
        mp[3] = cquantize->Ncolors[2];
        cinfo->err->msg_code = 0x5e;
        cinfo->err->emit_message(cinfo, 1);
    }
    else
    {
        (cinfo->err->msg_code = 0x5f, cinfo->err->msg_parm[0] = total_colors, cinfo->err->emit_message(cinfo, 1));
    }

    colormap =
        cinfo->mem->alloc_sarray(cinfo, 1, (unsigned int)total_colors, (unsigned int)cinfo->out_color_components);
    blkdist = total_colors;
    for (i = 0; i < cinfo->out_color_components; i++)
    {
        nci = cquantize->Ncolors[i];
        blksize = blkdist / nci;
        for (j = 0; j < nci; j++)
        {
            val = output_value(cinfo, i, j, nci - 1);
            for (ptr = j * blksize; ptr < total_colors; ptr += blkdist)
            {
                for (k = 0; k < blksize; k++)
                {
                    colormap[i][ptr + k] = (unsigned char)val;
                }
            }
        }
        blkdist = blksize;
    }
    cquantize->sv_colormap = colormap;
    cquantize->sv_actual = total_colors;
}

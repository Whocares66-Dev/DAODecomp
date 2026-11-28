struct jpeg_decompress_struct;
struct jpeg_memory_mgr
{
    void *unused[2];
    unsigned char **(__cdecl *alloc_sarray)(jpeg_decompress_struct *, int, unsigned int, unsigned int);
};
struct my_cquantizer
{
    char pad0[0x14];
    int sv_actual;
    unsigned char **colorindex;
    unsigned char is_padded;
    char pad1D[3];
    int Ncolors[4];
};
struct jpeg_decompress_struct
{
    char pad0[4];
    jpeg_memory_mgr *mem;
    char pad8[0x44];
    int dither_mode;
    char pad50[0x14];
    int out_color_components;
    char pad68[0x140];
    my_cquantizer *cquantize;
};

// Index of the largest input value mapped to output value j (jquant1.c).
// Same object file as create_colorindex (0x00A026F0): its body here gives the
// eax/ecx call convention.
static int largest_input_value(jpeg_decompress_struct *cinfo, int ci, int j, int maxj)
{
    return (int)(((long)(2 * j + 1) * 255 + maxj) / (2 * maxj));
}

// Builds the per-component color index tables (jquant1.c).
// FUNCTION: 0x00A02880
void create_colorindex(jpeg_decompress_struct *cinfo)
{
    my_cquantizer *cquantize = cinfo->cquantize;
    unsigned char *indexptr;
    int i, j, k, nci, blksize, val, pad;

    if (cinfo->dither_mode == 1)
    {
        pad = 255 * 2;
        cquantize->is_padded = 1;
    }
    else
    {
        pad = 0;
        cquantize->is_padded = 0;
    }

    cquantize->colorindex =
        (*cinfo->mem->alloc_sarray)(cinfo, 1, (unsigned int)(256 + pad), (unsigned int)cinfo->out_color_components);

    blksize = cquantize->sv_actual;

    for (i = 0; i < cinfo->out_color_components; i++)
    {
        nci = cquantize->Ncolors[i];
        blksize = blksize / nci;

        if (pad)
            cquantize->colorindex[i] += 255;

        indexptr = cquantize->colorindex[i];
        val = 0;
        k = largest_input_value(cinfo, i, 0, nci - 1);
        for (j = 0; j <= 255; j++)
        {
            while (j > k)
                k = largest_input_value(cinfo, i, ++val, nci - 1);
            indexptr[j] = (unsigned char)(val * blksize);
        }
        if (pad)
            for (j = 1; j <= 255; j++)
            {
                indexptr[-j] = indexptr[0];
                indexptr[255 + j] = indexptr[255];
            }
    }
}

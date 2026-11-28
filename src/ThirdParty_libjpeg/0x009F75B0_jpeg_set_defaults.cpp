struct jpeg_compress_struct;
struct jpeg_error_mgr
{
    void (*error_exit)(jpeg_compress_struct *);
    int pad[4];
    int msg_code;
    int msg_parm;
};
struct jpeg_memory_mgr
{
    void *(*alloc_small)(jpeg_compress_struct *, int, unsigned);
};
struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    jpeg_memory_mgr *mem;
    char pad8[12];
    int global_state;
    char pad18[32];
    int data_precision;
    char pad3c[8];
    void *comp_info;
    char pad48[48];
    unsigned char arith_dc_L[16], arith_dc_U[16], arith_ac_K[16];
    int num_scans, scan_info;
    unsigned char raw_data_in, arith_code, optimize_coding, CCIR601_sampling;
    int smoothing_factor, dct_method, restart_interval, restart_in_rows;
    unsigned char write_JFIF_header, JFIF_major_version, JFIF_minor_version, density_unit;
    short X_density, Y_density;
};
void FUN_009F7100(jpeg_compress_struct *, int, int);
void std_huff_tables();
void FUN_009F7530(jpeg_compress_struct *);
// FUNCTION: 0x009F75B0
void jpeg_set_defaults(jpeg_compress_struct *cinfo)
{
    if (cinfo->global_state != 100)
    {
        cinfo->err->msg_code = 20;
        cinfo->err->msg_parm = cinfo->global_state;
        (*cinfo->err->error_exit)(cinfo);
    }
    if (!cinfo->comp_info)
        cinfo->comp_info = (*cinfo->mem->alloc_small)(cinfo, 0, 0x348);
    cinfo->data_precision = 8;
    FUN_009F7100(cinfo, 75, 1);
    std_huff_tables();
    for (int i = 0; i < 16; i++)
    {
        cinfo->arith_dc_L[i] = 0;
        cinfo->arith_dc_U[i] = 1;
        cinfo->arith_ac_K[i] = 5;
    }
    cinfo->scan_info = 0;
    cinfo->num_scans = 0;
    cinfo->raw_data_in = 0;
    cinfo->arith_code = 0;
    cinfo->optimize_coding = 0;
    if (cinfo->data_precision > 8)
        cinfo->optimize_coding = 1;
    cinfo->CCIR601_sampling = 0;
    cinfo->smoothing_factor = 0;
    cinfo->dct_method = 0;
    cinfo->restart_interval = 0;
    cinfo->restart_in_rows = 0;
    cinfo->JFIF_major_version = 1;
    cinfo->JFIF_minor_version = 1;
    cinfo->density_unit = 0;
    cinfo->X_density = 1;
    cinfo->Y_density = 1;
    FUN_009F7530(cinfo);
}

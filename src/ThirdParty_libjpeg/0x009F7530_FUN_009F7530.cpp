struct jpeg_compress_struct;
struct jpeg_error_mgr
{
    void(__cdecl *error_exit)(jpeg_compress_struct *);
    int pad[4];
    int msg_code;
};
struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    int pad[9];
    int in_color_space;
};
void __cdecl jpeg_set_colorspace(jpeg_compress_struct *, int);
// Selects the output color space from the input color space, or reports an
// error.
// FUNCTION: 0x009F7530
void __cdecl FUN_009F7530(jpeg_compress_struct *cinfo)
{
    switch (cinfo->in_color_space)
    {
    case 1:
        jpeg_set_colorspace(cinfo, 1);
        return;
    case 2:
    case 3:
        jpeg_set_colorspace(cinfo, 3);
        return;
    case 4:
        jpeg_set_colorspace(cinfo, 4);
        return;
    case 5:
        jpeg_set_colorspace(cinfo, 5);
        return;
    case 0:
        jpeg_set_colorspace(cinfo, 0);
        return;
    default:
        cinfo->err->msg_code = 9;
        (*cinfo->err->error_exit)(cinfo);
        return;
    }
}

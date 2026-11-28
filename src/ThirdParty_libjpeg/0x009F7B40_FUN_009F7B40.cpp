struct jpeg_error_mgr
{
    void (*error_exit)(struct jpeg_common *cinfo);
    int unk4, unk8, unkC, unk10;
    int msg_code;
};
struct jpeg_common
{
    jpeg_error_mgr *err;
};
struct my_coef_controller
{
    int unk0, unk4;
    int iMCU_row_num;
};
struct jpeg_decompress_struct
{
    jpeg_error_mgr *err;
    char pad[0x144];
    my_coef_controller *coef;
};

void __fastcall start_iMCU_row(jpeg_decompress_struct *cinfo);

// Starts a coefficient-controller pass (libjpeg start_pass_coef).
// FUNCTION: 0x009F7B40
void FUN_009F7B40(jpeg_decompress_struct *cinfo, int pass_mode)
{
    my_coef_controller *coef = cinfo->coef;
    if (pass_mode != 2)
    {
        cinfo->err->msg_code = 4;
        cinfo->err->error_exit((jpeg_common *)cinfo);
    }
    coef->iMCU_row_num = 0;
    start_iMCU_row(cinfo);
}

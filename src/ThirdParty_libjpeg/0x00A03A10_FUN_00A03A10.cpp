struct jpeg_compress_struct;
struct jpeg_error_mgr
{
    void(__cdecl *error_exit)(jpeg_compress_struct *);
    int unk04[4];
    int msg_code;
};
struct jpeg_c_coef_controller
{
    void *unk00;
    void(__cdecl *compress_data)();
    int unk08;
    char pad0C[0x34];
    int unk40;
};
struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    char pad04[0x144];
    jpeg_c_coef_controller *coef;
};
void __fastcall start_iMCU_row(jpeg_compress_struct *);
void __cdecl compress_first_pass();
void __cdecl compress_output();
void __cdecl FUN_00A033E0();
// Selects the coefficient compression pass and initializes the iMCU row.
// FUNCTION: 0x00A03A10
void __cdecl FUN_00A03A10(jpeg_compress_struct *cinfo, int pass)
{
    jpeg_c_coef_controller *coef = cinfo->coef;
    coef->unk08 = 0;
    start_iMCU_row(cinfo);
    switch (pass)
    {
    case 0:
        if (coef->unk40)
        {
            cinfo->err->msg_code = 4;
            (*cinfo->err->error_exit)(cinfo);
        }
        coef->compress_data = FUN_00A033E0;
        break;
    case 2:
        if (!coef->unk40)
        {
            cinfo->err->msg_code = 4;
            (*cinfo->err->error_exit)(cinfo);
        }
        coef->compress_data = compress_output;
        break;
    case 3:
        if (!coef->unk40)
        {
            cinfo->err->msg_code = 4;
            (*cinfo->err->error_exit)(cinfo);
        }
        coef->compress_data = compress_first_pass;
        break;
    default:
        cinfo->err->msg_code = 4;
        (*cinfo->err->error_exit)(cinfo);
    }
}

struct jpeg_decompress_struct
{
    int pad[32];
    int unk80;
};
void __fastcall start_iMCU_row(jpeg_decompress_struct *);
// Initializes the row counter and starts the first iMCU row.
// FUNCTION: 0x009F9970
void FUN_009F9970(jpeg_decompress_struct *p)
{
    p->unk80 = 0;
    start_iMCU_row(p);
}

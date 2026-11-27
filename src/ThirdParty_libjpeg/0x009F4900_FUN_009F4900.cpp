void jpeg_destroy(void* cinfo);
// Tail-calls jpeg_destroy.
// FUNCTION: 0x009F4900
void FUN_009F4900(void* cinfo)
{
    jpeg_destroy(cinfo);
}

struct jpeg_decompress_struct;
typedef void (*marker_fn)(jpeg_decompress_struct *);
extern void reset_marker_reader(jpeg_decompress_struct *);
extern void read_markers(jpeg_decompress_struct *);
extern void read_restart_marker(jpeg_decompress_struct *);
extern void skip_variable(jpeg_decompress_struct *);
extern void get_interesting_appn(jpeg_decompress_struct *);
struct jpeg_memory_mgr
{
    void *(__cdecl *alloc_small)(jpeg_decompress_struct *, int, unsigned);
};
struct jpeg_marker_reader
{
    marker_fn reset, read, restart;
    int pad[3];
    marker_fn process_COM;
    marker_fn process_APPn[16];
    int discarded_bytes;
    void *length_limit[16];
};
struct jpeg_decompress_struct
{
    int pad0;
    jpeg_memory_mgr *mem;
    int pad8[(0x194 - 8) / 4];
    jpeg_marker_reader *marker;
};
// FUNCTION: 0x009F6CE0
void jinit_marker_reader(jpeg_decompress_struct *cinfo)
{
    jpeg_marker_reader *marker = (jpeg_marker_reader *)cinfo->mem->alloc_small(cinfo, 0, 0xa8);
    cinfo->marker = marker;
    marker->reset = reset_marker_reader;
    marker->read = read_markers;
    marker->restart = read_restart_marker;
    marker->process_COM = skip_variable;
    marker->discarded_bytes = 0;
    for (int i = 0; i < 16; ++i)
    {
        marker->process_APPn[i] = skip_variable;
        marker->length_limit[i] = 0;
    }
    marker->process_APPn[0] = get_interesting_appn;
    marker->process_APPn[14] = get_interesting_appn;
    reset_marker_reader(cinfo);
}

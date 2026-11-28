#include <stdio.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jconfig.vc>
#define JCONFIG_INCLUDED
#include <../third_party/src/libjpeg-6b/jpeg-6b/jpeglib.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jerror.h>

static void emit_byte(j_compress_ptr cinfo, int value)
{
    jpeg_destination_mgr *dest = cinfo->dest;
    *dest->next_output_byte++ = static_cast<JOCTET>(value);
    if (--dest->free_in_buffer == 0 && !dest->empty_output_buffer(cinfo))
    {
        ERREXIT(cinfo, JERR_CANT_SUSPEND);
    }
}

// Writes one byte of marker data through the compressor's destination manager.
// FUNCTION: 0x009FC7F0
void write_marker_byte(j_compress_ptr cinfo, int value)
{
    emit_byte(cinfo, value);
}

#pragma once
// Adapted from the Independent JPEG Group software, libjpeg 6b.
// For conditions of distribution and use, see third_party/src/libjpeg-6b/jpeg-6b/README.
#include <stdio.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jconfig.vc>
#ifndef JCONFIG_INCLUDED
#define JCONFIG_INCLUDED
#endif
#define JPEG_INTERNALS
#include <../third_party/src/libjpeg-6b/jpeg-6b/jpeglib.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jchuff.h>

typedef struct
{
    INT32 put_buffer;
    int put_bits;
    int last_dc_val[MAX_COMPS_IN_SCAN];
} savable_state;

typedef struct
{
    struct jpeg_entropy_encoder pub;

    savable_state saved;

    unsigned int restarts_to_go;
    int next_restart_num;

    c_derived_tbl *dc_derived_tbls[NUM_HUFF_TBLS];
    c_derived_tbl *ac_derived_tbls[NUM_HUFF_TBLS];

#ifdef ENTROPY_OPT_SUPPORTED
    long *dc_count_ptrs[NUM_HUFF_TBLS];
    long *ac_count_ptrs[NUM_HUFF_TBLS];
#endif
} huff_entropy_encoder;

typedef huff_entropy_encoder *huff_entropy_ptr;

typedef struct
{
    JOCTET *next_output_byte;
    size_t free_in_buffer;
    savable_state cur;
    j_compress_ptr cinfo;
} working_state;

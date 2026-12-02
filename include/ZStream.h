#pragma once
// sizeof 0x38 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class ZStream
{
  public:
    unsigned char *nextIn;                                                        // +0x0
    int avail_in;                                                                 // +0x4
    int total_in;                                                                 // +0x8
    int next_out;                                                                 // +0xC
    int avail_out;                                                                // +0x10
    int total_out;                                                                // +0x14
    int msg;                                                                      // +0x18
    int state;                                                                    // +0x1C
    void *(__cdecl *zalloc)(void *opaque, unsigned int count, unsigned int size); // +0x20
    void(__cdecl *zfree)(void *opaque, void *address);                            // +0x24
    int opaque;                                                                   // +0x28
    int data_type;                                                                // +0x2C
    int adler;                                                                    // +0x30
    unsigned int
        reserved; // +0x34 (a scalar: a char pad array here makes /GS add a cookie to stack ZStreams, 0x0090CDE0)
};
typedef char ZStream_off_nextIn[offsetof(ZStream, nextIn) == 0x0 ? 1 : -1];
typedef char ZStream_off_avail_in[offsetof(ZStream, avail_in) == 0x4 ? 1 : -1];
typedef char ZStream_off_total_in[offsetof(ZStream, total_in) == 0x8 ? 1 : -1];
typedef char ZStream_off_next_out[offsetof(ZStream, next_out) == 0xC ? 1 : -1];
typedef char ZStream_off_avail_out[offsetof(ZStream, avail_out) == 0x10 ? 1 : -1];
typedef char ZStream_off_total_out[offsetof(ZStream, total_out) == 0x14 ? 1 : -1];
typedef char ZStream_off_msg[offsetof(ZStream, msg) == 0x18 ? 1 : -1];
typedef char ZStream_off_state[offsetof(ZStream, state) == 0x1C ? 1 : -1];
typedef char ZStream_off_zalloc[offsetof(ZStream, zalloc) == 0x20 ? 1 : -1];
typedef char ZStream_off_zfree[offsetof(ZStream, zfree) == 0x24 ? 1 : -1];
typedef char ZStream_off_opaque[offsetof(ZStream, opaque) == 0x28 ? 1 : -1];
typedef char ZStream_off_data_type[offsetof(ZStream, data_type) == 0x2C ? 1 : -1];
typedef char ZStream_off_adler[offsetof(ZStream, adler) == 0x30 ? 1 : -1];
typedef char ZStream_size[sizeof(ZStream) == 0x38 ? 1 : -1];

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

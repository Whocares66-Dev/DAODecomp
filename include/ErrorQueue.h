#pragma once

#include <string.h>

struct FeslCallback
{
    struct
    {
        int dispatchThunk, callbackObject, callbackFunction, unkC, unk10;
    } prefix;
    int unk14;
};

struct ErrorCase
{
    int code;
    int statusCallbackContext;
    char payload[16];
    FeslCallback statusCallback;
    FeslCallback callback;
    unsigned size;
};

class ErrorQueue
{
  public:
    bool AddNewErrorCase(int code, FeslCallback callback, const void *payload,
                         volatile unsigned size); // 0x00420F30
    bool FUN_00420E70(ErrorCase *out);            // 0x00420E70
    bool FUN_00420FF0(unsigned code, unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f,
                      unsigned state); // 0x00420FF0
    int count;                         // +0x0 own, 1 files
    ErrorCase cases[10];               // +0x4 own, 1 files [width from tsv]
};

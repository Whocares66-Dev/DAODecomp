#pragma once

#include <string.h>
#include "Fesl/MemberCallback.h"

struct FeslCallback
{
    struct
    {
        int dispatchThunk, callbackObject, callbackFunction, word3, word4;
    } prefix;
    int word5;

    __forceinline void Clear()
    {
        prefix.dispatchThunk = 0;
        prefix.callbackObject = 0;
        memset(&prefix.callbackFunction, 0, 16);
    }
};

struct ErrorCase
{
    int code;
    void *statusCallbackContext;
    char payload[16];
    Fesl::MemberCallback statusCallback;
    FeslCallback callback;
    unsigned size;
};

class ErrorQueue
{
  public:
    ErrorQueue(); // 0x0042A0F0
    bool AddNewErrorCase(int code, FeslCallback callback, const void *payload,
                         unsigned size);          // 0x00420F30
    bool Pop(ErrorCase *out);                     // 0x00420E70
    bool AddNewErrorCase(int code, Fesl::MemberCallback callback, void *context); // 0x00420FF0
    int count;                         // +0x0
    ErrorCase cases[10];               // +0x4
};

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ErrorQueue.h"

#include "Fesl/DebugImpl.h"

extern Fesl::Debug *DAT_00C1D9E8;

// FUNCTION: 0x00420E70
bool ErrorQueue::FUN_00420E70(ErrorCase *out)
{
    --count;
    if (count >= 0 && count < 10)
    {
        out->statusCallback = cases[count].statusCallback;
        out->code = cases[count].code;
        out->statusCallbackContext = cases[count].statusCallbackContext;
        out->callback = cases[count].callback;
        out->size = cases[count].size;
        memcpy(out->payload, cases[count].payload, out->size);
        return true;
    }
    count = -1;
    return false;
}

// FUNCTION: 0x00420F30
bool ErrorQueue::AddNewErrorCase(int code, FeslCallback callback, const void *payload, volatile unsigned size)
{
    if (count == -1)
        count = 0;
    if (count < 10)
    {
        cases[count].code = code;
        FeslCallback &dest = cases[count].callback;
        dest.prefix = callback.prefix;
        unsigned requested = size;
        dest.unk14 = callback.unk14;
        unsigned length = requested;
        if (requested > 16)
        {
            length = 16;
            DAT_00C1D9E8->Printf(0,
                                 "ErrorQueue::AddNewErrorCase exceeded max payload "
                                 "size, payload truncated from %d down to %d bytes\n",
                                 requested, 16);
        }
        cases[count].size = length;
        memcpy(cases[count].payload, payload, length);
        ++count;
        return true;
    }
    return false;
}

// FUNCTION: 0x00420FF0
bool ErrorQueue::FUN_00420FF0(unsigned code, unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f,
                              unsigned state)
{
    if (count == -1)
    {
        count = 0;
    }
    else if (count < 10)
    {
        // Use the existing count.
    }
    else
    {
        return false;
    }
    cases[count].code = code;
    int i = count;
    cases[i].statusCallback.prefix.dispatchThunk = a;
    FeslCallback *callback = &cases[i].statusCallback;
    callback->prefix.callbackObject = b;
    callback->prefix.callbackFunction = c;
    callback->prefix.unkC = d;
    callback->prefix.unk10 = e;
    callback->unk14 = f;
    cases[count].statusCallbackContext = state;
    ++count;
    return true;
}

// Clears the ten error cases and marks the queue empty.
// FUNCTION: 0x0042A0F0
ErrorQueue::ErrorQueue()
{
    ErrorCase *errorCase = cases;
    int count = 9;
    do
    {
        errorCase->statusCallback.Clear();
        errorCase->callback.Clear();
        errorCase->code = 0;
        errorCase->payload[0] = 0;
        errorCase->statusCallbackContext = 0;
        errorCase->size = 0;
        ++errorCase;
        --count;
    } while (count >= 0);
    this->count = -1;
}

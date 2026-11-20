typedef void (__thiscall *Callback)(void*);
// Calls the callback on each element in reverse order.
// FUNCTION: 0x00416DA0
void __stdcall FUN_00416DA0(char* data, int stride, int count, Callback callback)
{
    data += stride * count;
    while (--count >= 0) {
        data -= stride;
        callback(data);
    }
}

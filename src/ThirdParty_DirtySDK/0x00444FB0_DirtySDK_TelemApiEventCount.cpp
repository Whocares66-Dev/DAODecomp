namespace DirtySDK {
// FUNCTION: 0x00444FB0
int __fastcall TelemApiEventCount(void* events) {
    if (events == 0) {
        return 0;
    }
    unsigned flags = *(unsigned*)((char*)events + 0x678);
    if ((flags & 1) != 0) {
        return 0;
    }
    if ((flags & 2) != 0) {
        return *(int*)((char*)events + 0x66c);
    }
    unsigned tail = *(unsigned*)((char*)events + 0x674);
    unsigned head = *(unsigned*)((char*)events + 0x670);
    if (tail >= head) {
        return (tail - head) + 1;
    }
    return (*(int*)((char*)events + 0x66c) - head) + 1 + tail;
}
}

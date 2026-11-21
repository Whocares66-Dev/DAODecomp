#include <string.h>
#pragma function(memcpy)

typedef unsigned char Byte;

__forceinline int Min(int a, int b) {
    return a < b ? a : b;
}

class StreamState {
public:
    char pad0[0x40];
    int position;
    char pad44[8];
    int unk4C;  // Logical read position, which can lag behind the inflater.
    int unk50;  // Next write offset in history.
    int unk54;  // Number of valid bytes in history.
    Byte history[1024];

    int FUN_00916CD0(Byte* out, int count);
    int FUN_00916E00(Byte* out, int count);
    __forceinline void RetainSmall(Byte* out, int bytesRead, int space);
};

__forceinline void StreamState::RetainSmall(Byte* out, int bytesRead, int space) {
    int first = Min(space, bytesRead);
    if (first > 0) {
        memcpy(history + static_cast<volatile int&>(unk50), out, first);
        out += first;
        unk50 += first;
    }
    if (bytesRead > first) {
        unk50 = bytesRead - first;
        memcpy(history, out, bytesRead - first);
    }
    if (unk54 < 1024) {
        unk54 += bytesRead;
        if (unk54 > 1024)
            unk54 = 1024;
    }
}

// Reads buffered bytes after a backward seek, then inflates and retains any new bytes.
// FUNCTION: 0x00916E00
int StreamState::FUN_00916E00(Byte* out, int count) {
    volatile int copied = 0;
    if (unk4C < position) {
        int available = position - unk4C;
        int remaining = available > count ? count : available;
        int fromHistory = remaining;
        if (available > unk50) {
            int start = unk54 - available + unk50;
            int first = unk54 - start;
            if (first > remaining)
                first = remaining;
            memcpy(out, history + start, first);
            available -= first;
            remaining -= first;
            out += first;
        }
        if (remaining > 0) {
            memcpy(out, history + unk50 - available, remaining);
            out += remaining;
        }
        count -= fromHistory;
        unk4C += fromHistory;
        copied = fromHistory;
    }

    if (count > 0) {
        int bytesRead = FUN_00916CD0(out, count);
        if (bytesRead >= 1024) {
            unk50 = 1024;
            unk54 = 1024;
            memcpy(history, out + bytesRead - 1024, 1024);
        } else if (bytesRead > 0) {
            RetainSmall(out, bytesRead, 1024 - unk50);
        }
        unk4C = position;
        return copied + bytesRead;
    }
    return copied;
}

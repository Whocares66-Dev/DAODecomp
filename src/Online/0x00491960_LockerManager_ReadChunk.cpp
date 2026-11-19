// Candidate for 0x00491960 LockerManager::ReadChunk.

extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

class LockerManager {
public:
    char pad0[0x28fc];
    int unk28fc;

    int ReadChunk(void* transfer, int count);
};

// FUNCTION: 0x00491960
int LockerManager::ReadChunk(void* transfer, int count)
{
    char* t = (char*)transfer;
    *(int*)(t + 0x28cc) += count;
    int pos = *(int*)(t + 0x28cc);
    int n = 0x1000;
    int end = *(int*)(t + 0x28d0);
    if (!(pos + 0x1000 <= end)) {
        n = end - pos;
        if (n < 0) {
            return n;
        }
    }
    if (unk28fc == 0) {
        return n;
    }
    if (n == 0) {
        return 0;
    }
    memcpy(t + *(int*)(t + 0x28c8) * 0x1000 + 0x8c8, (char*)unk28fc + pos, n);
    return n;
}

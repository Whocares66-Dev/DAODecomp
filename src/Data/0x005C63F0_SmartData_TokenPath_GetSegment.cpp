// Candidate for 0x005C63F0 SmartData::TokenPath::GetSegment.

namespace SmartData {
class TokenPath {
public:
    int pad0;                 // +0x00
    int heapPtr;              // +0x04 (inline buffer starts here when count < 8)
    int unk8[4];              // +0x08
    unsigned count;           // +0x18
    int segs[64][2];          // +0x1c: {start, length} pairs, stride 8

    void* GetSegment(void* out, unsigned index);
};
}

class SegmentSink {
public:
    void FUN_004C2540(const wchar_t* text, unsigned length);
};

// FUNCTION: 0x005C63F0
void* SmartData::TokenPath::GetSegment(void* out, unsigned index)
{
    volatile int tmp = 0;
    wchar_t* base;
    if (count >= 8)
        base = (wchar_t*)heapPtr;
    else
        base = (wchar_t*)((char*)this + 4);
    ((SegmentSink*)out)->FUN_004C2540(base + segs[index][0], (unsigned)segs[index][1]);
    return out;
}

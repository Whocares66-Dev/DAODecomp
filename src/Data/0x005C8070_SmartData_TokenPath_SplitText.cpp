namespace std {
struct wstring {
    int pad[7];
    unsigned find(unsigned short c, unsigned off);
};
}

namespace SmartData {
class TokenPath {
public:
    std::wstring text;        // +0x00 (0x1c bytes)
    int unk1C[28];            // +0x1c .. +0x88
    int segs[64][2];

    static void __stdcall SplitText(void* text, unsigned short sep, void* pairs, void* count);
};
}

struct SplitPair {
    int start;
    int length;
    SplitPair(unsigned a, unsigned b) : start(a), length(b) {}
};

// FUNCTION: 0x005C8070
void __stdcall SmartData::TokenPath::SplitText(void* text, unsigned short sep, void* pairs, void* count)
{
    std::wstring* s = (std::wstring*)text;
    SplitPair* p = (SplitPair*)pairs;
    int* c = (int*)count;
    unsigned pos = 0;
    unsigned found = s->find(sep, 0);
    while (found != 0xffffffff) {
        if (pos < found) {
            int n = *c;
            if (n < 9) {
                p[n] = SplitPair(pos, found - pos);
                *c += 1;
            }
        }
        pos = found + 1;
        found = s->find(sep, pos);
    }
    unsigned end = (unsigned)s->pad[5];
    if (pos < end) {
        int n = *c;
        if (n < 9) {
            p[n].start = pos;
            p[n].length = end - pos;
            *c += 1;
        }
    }
}

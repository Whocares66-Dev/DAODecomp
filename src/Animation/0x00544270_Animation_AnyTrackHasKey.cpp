namespace Animation {
class Track {
public:
    static bool __stdcall AnyTrackHasKey(void* base, unsigned int count, int stride, int start);
};
}

// FUNCTION: 0x00544270
bool __stdcall Animation::Track::AnyTrackHasKey(void* base, unsigned int count, int stride, int start)
{
    bool result = false;
    unsigned int i = 0;
    if (0 < count) {
        int step = stride * 8;
        char* p = (char*)base + start * 8;
        do {
            if (*(int*)p != 0) {
                result = true;
                break;
            }
            ++i;
            p += step;
        } while (i < count);
    }
    return result;
}

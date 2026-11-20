namespace std {
template<class T> struct char_traits;
template<class T, class Traits> struct basic_streambuf {
    virtual void f0();
    virtual unsigned short f1(unsigned short);
    int pad[8];
    unsigned short** unk24;
    int pad28[3];
    int* unk34;
};
}
typedef std::basic_streambuf<wchar_t, std::char_traits<wchar_t> > Stream;
struct Result { int a; bool b; Stream* stream; };
// Writes a repeated character through a stream buffer and returns iterator state.
// FUNCTION: 0x004088C0
void FUN_004088C0(int unused, Result* out, Result state, unsigned short ch, unsigned count) {
    Stream* stream = state.stream;
    while (count > 0) {
        if (!stream) goto failed;
        {
            unsigned short result;
            if (*stream->unk24 && *stream->unk34 > 0) {
                --*stream->unk34;
                unsigned short* p = *stream->unk24;
                *stream->unk24 = p + 1;
                *p = ch;
                result = ch;
            } else {
                result = stream->f1(ch);
            }
            if (result == 0xffff) goto failed;
        }
        goto next;
    failed:
        state.b = true;
    next:
        --count;
    }
    *out = state;
}










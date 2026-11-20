class GUTF8Util { public: static void __stdcall DecodeString(unsigned short*, const char*, int); };
unsigned int __stdcall FUN_0090E7B0(const char**);
// FUNCTION: 0x0090ED00
void __stdcall GUTF8Util::DecodeString(unsigned short* dst, const char* utf8, int bytes) {
    if (bytes == -1) {
        unsigned int ch = FUN_0090E7B0(&utf8);
        while (ch) {
            if (ch >= 0xffff) ch = 0xfffd;
            *dst++ = (unsigned short)ch;
            ch = FUN_0090E7B0(&utf8);
        }
    } else {
        while (bytes > 0) {
            unsigned int ch = FUN_0090E7B0(&utf8);
            --bytes;
            if (!ch) break;
            if (ch >= 0xffff) ch = 0xfffd;
            *dst++ = (unsigned short)ch;
        }
    }
    *dst = 0;
}

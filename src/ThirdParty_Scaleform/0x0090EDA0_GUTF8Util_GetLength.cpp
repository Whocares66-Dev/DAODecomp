class GUTF8Util { public: static int __stdcall GetLength(const char*, int); };
int __stdcall FUN_0090E7B0(const char**);
// FUNCTION: 0x0090EDA0
int __stdcall GUTF8Util::GetLength(const char* utf8, int bytes) {
    const char* start = utf8;
    const char* p = utf8;
    int length = 0;
    if (bytes != -1) {
        while (p - start < bytes && FUN_0090E7B0(&p)) ++length;
    } else {
        while (FUN_0090E7B0(&p)) ++length;
    }
    return length;
}

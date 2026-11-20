#pragma optimize("s", on)
#pragma optimize("y", off)
extern int DAT_00C3EEE0;
int* _errno();
void _invalid_parameter(void*, void*, unsigned int, const char*, unsigned int);
int __ascii_stricmp(const char*, const char*);
int _stricmp_l(const char*, const char*, void*);

// FUNCTION: 0x008EAB00
int _stricmp(const char* a, const char* b) {
    if (DAT_00C3EEE0 == 0) {
        if (a == 0) {

            *_errno() = 0x16;
            _invalid_parameter(0, 0, 0, 0, 0);
            return 0x7fffffff;
        }
        if (b == 0) {
            *_errno() = 0x16;
            _invalid_parameter(0, 0, 0, 0, 0);
            return 0x7fffffff;
        }
        return __ascii_stricmp(a, b);
    } else {
        return _stricmp_l(a, b, 0);
    }
}



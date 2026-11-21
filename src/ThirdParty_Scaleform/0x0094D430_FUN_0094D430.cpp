extern "C" long __cdecl strtol(const char*, char**, int);
// Parses a numeric level or a _level-prefixed numeric level.
// FUNCTION: 0x0094D430
long __cdecl FUN_0094D430(char* s, char** end, bool sensitive)
{
    if (*s >= '0' && *s <= '9') {
        char* original = s;
        s = 0;
        long value = strtol(original, &s, 10);
        *end = s;
        return value;
    }
    if (*s == '_') {
        if (sensitive) {
            if (s[1] != 'l' || s[2] != 'e' || s[3] != 'v' || s[4] != 'e' || s[5] != 'l') return -1;
        } else {
            if ((s[1] != 'l' && s[1] != 'L') || (s[2] != 'e' && s[2] != 'E') || (s[3] != 'v' && s[3] != 'V') || (s[4] != 'e' && s[4] != 'E') || (s[5] != 'l' && s[5] != 'L')) return -1;
        }
        char* digits = s + 6;
        if (s[6] >= '0' && s[6] <= '9') {
            char* p = 0;
            long value = strtol(digits, &p, 10);
            *end = p;
            return value;
        }
    }
    return -1;
}


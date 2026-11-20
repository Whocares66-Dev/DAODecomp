int __stdcall FUN_0090E7B0(const char**);

// Tests whether a path is absolute or empty.
// FUNCTION: 0x0090C3A0
bool __cdecl FUN_0090C3A0(const char* path)
{
    if (!path || !*path) return true;
    int c = FUN_0090E7B0(&path);
    if (c == '/' || c == '\\') return true;
    while (c) {
        if (c == ':') {
            c = FUN_0090E7B0(&path);
            if (c == '/' || c == '\\') return true;
        } else if (c == '/' || c == '\\') {
            return false;
        }
        c = FUN_0090E7B0(&path);
    }
    return false;
}

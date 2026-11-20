#pragma optimize("s", on)
#pragma optimize("y", off)
extern "C" int* _errno();
extern "C" char* _fullpath(char*, const char*, unsigned int);
// FUNCTION: 0x008E3D5E
char* _fullpath_helper(char* output, const char* path, unsigned int maxLength, char** resolvedPath)
{
    int savedErrno = *_errno();
    *_errno() = 0;
    char* result = _fullpath(output, path, maxLength);
    int* error = _errno();
    if (result) {
        *error = savedErrno;
        return result;
    }
    if (*error != 0x22)
        return 0;
    *_errno() = savedErrno;
    return *resolvedPath = _fullpath(0, path, 0);
}

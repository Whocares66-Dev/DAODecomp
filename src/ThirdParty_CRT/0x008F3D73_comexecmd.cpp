extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern "C" int __cdecl _cenvarg(char**, char**, char**, char**, char*);
extern "C" int __cdecl _dospawn(int, char*, char*, char*);
extern "C" void __cdecl free(void*);

#pragma optimize("sy", on)
#pragma optimize("y", off)
// FUNCTION: 0x008F3D73
int __cdecl comexecmd(char* path, char** argv, char** envp)
{
    char* args;
    char* env;
    if (!path) {
        *_errno() = 22;
        _invalid_parameter(0, 0, 0, 0, 0);
        return -1;
    }
    if (!argv) { *_errno() = 22; _invalid_parameter(0, 0, 0, 0, 0); return -1; }
    if (_cenvarg(argv, envp, &args, &env, path) == -1)
        return -1;
    int result = _dospawn(2, path, args, env);
    free(args);
    free(env);
    return result;
}




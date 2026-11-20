extern int* _errno();

// Maps the current CRT errno value to a Scaleform status code.
// FUNCTION: 0x0041C590
int FUN_0041C590() {
    int* error = _errno();
    if (*error == 2) {
        return 0x1001;
    }

    error = _errno();
    if (*error != 0x0d) {
        error = _errno();
        if (*error != 1) {
            error = _errno();
            return (*error == 0x1c) + 0x1003;
        }
    }
    return 0x1002;
}

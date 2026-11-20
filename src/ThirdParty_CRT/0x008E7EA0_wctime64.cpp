struct tm { int fields[9]; };
extern "C" int* _errno();
extern "C" void _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern "C" int _localtime64_s(tm*, const __int64*);
extern "C" wchar_t* _wasctime(const tm*);
#pragma optimize("ys", on)
// FUNCTION: 0x008E7EA0
wchar_t* _wctime64(const __int64* t) {
    tm value;
    if (!t) {
        *_errno() = 22;
        _invalid_parameter(0, 0, 0, 0, 0);
    } else if (*t < 0) {
        *_errno() = 22;
    } else if (!_localtime64_s(&value, t)) {
        return _wasctime(&value);
    }
    return 0;
}

extern double _strtod_l(const char*, char**, void*);
#pragma optimize("s", on)
// FUNCTION: 0x008EDAE6
double strtod(const char* nptr, char** endptr) { return _strtod_l(nptr, endptr, 0); }


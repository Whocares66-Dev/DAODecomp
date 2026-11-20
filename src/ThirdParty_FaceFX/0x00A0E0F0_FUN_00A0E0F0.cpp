__forceinline bool IsWriting(int m) {bool r = false; if (m == 4 || m == 2 || m == 3) r = true; return r;}
typedef void (__thiscall *Method)(void*, void*, int);
// Transfers four bytes through the stream, reversing their order when required.
// FUNCTION: 0x00A0E0F0
void* FUN_00A0E0F0(int* stream, float* value)
{
    if (*((char*)stream + 12)) {
        if (IsWriting(stream[1])) {
            if (stream[2] == 1) {
                float temp = *value;
                unsigned i = 0, j = 3;
                do {
                    ((char*)&temp)[i] ^= ((char*)&temp)[j];
                    ((char*)&temp)[j] ^= ((char*)&temp)[i];
                    ((char*)&temp)[i] ^= ((char*)&temp)[j];
                    ++i; --j;
                } while (i < j);
                (*(Method**)*stream)[5]((void*)*stream, &temp, 4);
            } else (*(Method**)*stream)[5]((void*)*stream, value, 4);
        } else {
            (*(Method**)*stream)[4]((void*)*stream, value, 4);
            if (stream[2] == 1) {
                unsigned i = 0, j = 3;
                do {
                    ((char*)value)[i] ^= ((char*)value)[j];
                    ((char*)value)[j] ^= ((char*)value)[i];
                    ((char*)value)[i] ^= ((char*)value)[j];
                    ++i; --j;
                } while (i < j);
            }
        }
    }
    return stream;
}


// Updates the low flag bit and invokes the corresponding callback when it changes.
// FUNCTION: 0x00980C30
void __fastcall FUN_00980C30(int* self, void*, unsigned char value)
{
    int* obj = (int*)self[1];
    unsigned char* flags = (unsigned char*)&self[2];
    if (obj && (*flags & 1) != value) {
        if (!(*flags & 1))
            ((void (__fastcall *)(int*, int))((void**)obj[2])[1])(obj, 0);
        else
            ((void (__fastcall *)(int*))((void**)obj[2])[0])(obj);
    }
    if (value) *flags |= 1;
    else *flags &= ~1;
}

// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
// FUNCTION: 0x009030CF
int __cdecl _ValidateRead(const void* data, unsigned int size)
{
    int valid = 1;
    if (data == 0)
        valid = 0;
    return valid;
}

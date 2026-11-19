// FUNCTION: 0x00A36980
class CResGFF {
public:
    static unsigned int __stdcall GetStructFieldCount(void* structEntry);
};

unsigned int __stdcall CResGFF::GetStructFieldCount(void* structEntry)
{
    if (structEntry == 0) {
        return 0xffffffff;
    }
    return *(unsigned int*)((char*)structEntry + 8);
}

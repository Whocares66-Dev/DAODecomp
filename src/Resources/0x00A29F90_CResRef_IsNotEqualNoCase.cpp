int __cdecl tolower(int c);

class CResRef {
public:
    int pad0[8];
    char unk20;
    char unk21[0x20];
    int IsNotEqualNoCase(char* name);
};

// FUNCTION: 0x00A29F90
int CResRef::IsNotEqualNoCase(char* name) {
    unsigned int i = 0;
    do {
        int a = tolower((int)name[i]);
        int b = tolower((int)(unsigned char)unk21[i]);
        if (a != b) {
            return 1;
        }
        if (a == 0) {
            break;
        }
        ++i;
    } while (i < 0x20);
    return 0;
}

namespace ECFileAccess {
class JPGFileAccess {
public:
    bool ReadExifSoftwareTag(void* p, unsigned int a, unsigned int b);
    bool ReadExifMakerNote(void* p, unsigned int a, unsigned int b);
    bool ReadExifIfd(void* p, int offset);
};
}

// FUNCTION: 0x004E3590
bool ECFileAccess::JPGFileAccess::ReadExifIfd(void* p, int offset)
{
    char* base = (char*)p;
    bool ok = true;
    unsigned short raw = *(unsigned short*)(base + offset);
    unsigned char* entry = (unsigned char*)(base + offset + 2);
    if (raw > 0) {
        unsigned int count = raw;
        do {
            unsigned int tag = *(unsigned short*)entry;
            bool r;
            switch (tag) {
            case 0x131:
                r = ReadExifSoftwareTag(p, *(unsigned int*)(entry + 8), *(unsigned int*)(entry + 4));
                break;
            case 0x8769:
                r = ReadExifIfd(p, *(int*)(entry + 8));
                break;
            case 0x927c:
                r = ReadExifMakerNote(p, *(unsigned int*)(entry + 8), *(unsigned int*)(entry + 4));
                break;
            default:
                entry += 12;
                continue;
            }
            ok = ok & r;
            entry += 12;
        } while (--count != 0);
    }
    return ok;
}

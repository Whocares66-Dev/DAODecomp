namespace ECFileAccess {
class FileAccess {
public:
    unsigned long Seek(unsigned char origin, long distance, long distanceHigh);
    void Read(void* buf, unsigned int size, int count);
};

class JPGFileAccess : public FileAccess {
public:
    bool ReadExifBlock(unsigned int size);
    bool ReadExif();
};
}

extern unsigned char DAT_00af0460;

// FUNCTION: 0x004E3670
bool ECFileAccess::JPGFileAccess::ReadExif()
{
    unsigned char buf[12];
    Seek(DAT_00af0460, 0, 0);
    Read(buf, 0xc, 1);
    if (*(int*)&buf[0] == (int)0xe1ffd8ff && *(int*)&buf[6] == 0x66697845) {
        unsigned int len = (unsigned int)buf[4] * 0x100 + (unsigned int)buf[5] - 8;
        return ReadExifBlock(len);
    }
    return false;
}

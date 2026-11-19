namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
    void* handle;
    unsigned int Tell();
    unsigned long Seek(unsigned char origin, long distance, long distanceHigh);
    unsigned int Write(void* buffer, unsigned int elementSize, unsigned int count);
};

class PNGFileAccess : public FileAccess {
public:
    void WriteDescriptionAndEndChunks();
    int pad0[(0x448 - 8) / 4];
    unsigned char descriptionWritten;
};
}

extern unsigned char DAT_00AF0460;
extern unsigned char DAT_00AF0462;
extern unsigned char DAT_00B58CEC[];

// FUNCTION: 0x00A39650
void ECFileAccess::PNGFileAccess::WriteDescriptionAndEndChunks() {
    if (handle != (void*)-1 && descriptionWritten == 0) {
        unsigned char buf[12];
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        buf[3] = 0;
        buf[4] = 0x49;
        buf[5] = 0x45;
        buf[6] = 0x4e;
        buf[7] = 0x44;
        buf[8] = 0xae;
        buf[9] = 0x42;
        buf[10] = 0x60;
        buf[11] = 0x82;
        unsigned int distance = Tell();
        Seek(DAT_00AF0462, -12, -1);
        Write(DAT_00B58CEC, 0x36, 1);
        Write(buf, 0xc, 1);
        descriptionWritten = 1;
        Seek(DAT_00AF0460, (long)distance, 0);
    }
}

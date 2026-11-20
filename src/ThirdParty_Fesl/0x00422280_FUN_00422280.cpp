struct FeslDateTime {
    unsigned char unk00;
    unsigned char pad01[31];
    int unk20;
    int vftablePtr;
    unsigned char yearFlag;
    unsigned char monthFlag;
    unsigned short year;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    FeslDateTime();
};
// FUNCTION: 0x00422280
FeslDateTime::FeslDateTime() {
    yearFlag = 1;
    monthFlag = 1;
    year = 0x7b2;
    vftablePtr = 0xae8988;
    day = 0;
    hour = 0;
    minute = 0;
    unk00 = 0;
    unk20 = 0;
}

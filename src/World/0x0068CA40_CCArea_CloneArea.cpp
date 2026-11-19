class CCArea {
public:
    CCArea(const CCArea& source);
    char pad0[0x6E8];
    void* Clone();
};

// FUNCTION: 0x0068CA40
void* CCArea::Clone()
{
    return new CCArea(*(CCArea*)((char*)this - 0xD4));
}

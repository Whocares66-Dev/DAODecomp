class CCArea {
public:
    void* CloneArea();
    void* Clone();
};

// FUNCTION: 0x0068CAC0
void* CCArea::Clone()
{
    void* p = CloneArea();
    if (p != 0) {
        return (char*)p + 0xd4;
    }
    return 0;
}

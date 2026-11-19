// Candidate for 0x00876680 D3DDriver::ToD3DXImageFileFormat.

class D3DDriver {
public:
    static unsigned ToD3DXImageFileFormat(unsigned format);
};

// FUNCTION: 0x00876680
unsigned D3DDriver::ToD3DXImageFileFormat(unsigned format)
{
    switch (format) {
    case 0:
        return 0;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 3;
    case 4:
        return 1;
    default:
        return 0;
    }
}

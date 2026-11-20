class GImageBase { public: int pad[3]; static int __stdcall GetBytesPerPixel(int format); };

// FUNCTION: 0x00419310
int __stdcall GImageBase::GetBytesPerPixel(int format)
{
    switch (format) {
    case 8:
    case 9:
    case 100:
        return 1;
    case 1:
        return 4;
    case 2:
        return 3;
    default:
        return 0;
    }
}

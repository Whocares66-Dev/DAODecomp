// Candidate for 0x00A5CA20 AnimBase::FormatModelKey.

namespace ECBase {
class ECString {
public:
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

class AnimBase {
public:
    static void __stdcall FormatModelKey(unsigned int value, void* dest);
};

// FUNCTION: 0x00A5CA20
void __stdcall AnimBase::FormatModelKey(unsigned int value, void* dest)
{
    ECBase::ECString::Format(dest, (unsigned short*)L"%u", value & 0x7fffffff);
}

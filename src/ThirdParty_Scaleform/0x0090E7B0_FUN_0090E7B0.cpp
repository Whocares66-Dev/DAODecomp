// Decodes one UTF-8 sequence, advancing the input pointer.
// FUNCTION: 0x0090E7B0
unsigned int __stdcall FUN_0090E7B0(const char** input)
{
    char c = **input;
    if (!c) return 0;
    ++*input;
    if ((c & 0x80) == 0) return c;
    unsigned int value;
    if ((c & 0xe0) == 0xc0) {
        value = (c & 0x1f) << 6;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f);
        if (value < 0x80) return 0xfffd;
        return value;
    }
    else if ((c & 0xf0) == 0xe0) {
        value = (c & 0xf) << 12;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 6;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f);
        if (value < 0x800) return 0xfffd;
        if (value - 0xd800 <= 0x7ff || value == 0xfffe || value == 0xffff) return 0xfffd;
        return value;
    }
    else if ((c & 0xf8) == 0xf0) {
        value = (c & 0x7) << 18;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 12;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 6;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f);
        if (value < 0x10000) return 0xfffd;
        return value;
    }
    else if ((c & 0xfc) == 0xf8) {
        value = (c & 0x3) << 24;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 18;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 12;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 6;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f);
        if (value < 0x200000) return 0xfffd;
        return value;
    }
    else if ((c & 0xfe) == 0xfc) {
        value = (c & 0x1) << 30;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 24;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 18;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 12;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f) << 6;
        c = **input;
        if (!c) return 0;
        if ((c & 0xc0) != 0x80) return 0xfffd;
        ++*input;
        value |= (c & 0x3f);
        if (value < 0x4000000) return 0xfffd;
        return value;
    }
    return 0xfffd;
}

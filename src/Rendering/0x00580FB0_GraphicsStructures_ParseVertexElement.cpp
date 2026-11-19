namespace GraphicsStructures {
int __cdecl ParseFloatList(unsigned char* out, const wchar_t* text, int stride);
int __cdecl ParseVertexD3DColor(unsigned char* out, const wchar_t* text);
int __cdecl ParseVertexUDec3(unsigned char* out, const wchar_t* text);
int __cdecl ParseVertexFloat16(unsigned char* out, const wchar_t* text, int count);
int __cdecl ParseVertexInt16(unsigned char* out, const wchar_t* text, int count);
int __cdecl ParseVertexByte4(unsigned char* out, const wchar_t* text);

// FUNCTION: 0x00580FB0
int __cdecl ParseVertexElement(unsigned char* out, int declType, const wchar_t* text)
{
    switch (declType) {
    case 0:
        return ParseFloatList(out, text, 1);
    case 1:
        return ParseFloatList(out, text, 2);
    case 2:
        return ParseFloatList(out, text, 3);
    case 3:
        return ParseFloatList(out, text, 4);
    case 4:
        return ParseVertexD3DColor(out, text);
    case 5:
    case 8:
        return ParseVertexByte4(out, text);
    case 6:
    case 9:
        return ParseVertexInt16(out, text, 2);
    case 7:
    case 10:
        return ParseVertexInt16(out, text, 4);
    default:
        return 0;
    case 0xd:
    case 0xe:
        return ParseVertexUDec3(out, text);
    case 0xf:
        return ParseVertexFloat16(out, text, 2);
    case 0x10:
        return ParseVertexFloat16(out, text, 4);
    }
}
}

namespace Endian {
void __cdecl SwapUInt16Array(void* p, int count);
void __cdecl SwapUInt32Array(void* p, int count);
void __cdecl SwapUInt64Array(void* p, int count);
void __cdecl SwapVector3Array(void* p, int count);
void __cdecl SwapVector4Array(void* p, int count);
void __cdecl SwapColorArray(void* p, int count);
}

namespace Stub {
void __cdecl SwapUInt32ArrayB(void* p, int count);
void __cdecl SwapUInt64ArrayB(void* p, int count);
void __cdecl SwapVector4ArrayB(void* p, int count);
void __cdecl SwapUInt32ArrayC(void* p, int count);
void __cdecl SwapUInt64ArrayC(void* p, int count);
void __cdecl SwapUInt16ArrayB(void* p, int count);
}

namespace Gff4 {
void __cdecl SwapMatrix4x4fArray(void* data, int count);

// FUNCTION: 0x00A2A430
void __cdecl SwapPrimitiveArray(unsigned int type, void* data, int count)
{
    switch (type) {
    case 2:
        Endian::SwapUInt16Array(data, count);
        return;
    case 3:
        Stub::SwapUInt16ArrayB(data, count);
        return;
    case 4:
        Endian::SwapUInt32Array(data, count);
        return;
    case 5:
        Stub::SwapUInt32ArrayB(data, count);
        return;
    case 6:
        Endian::SwapUInt64Array(data, count);
        return;
    case 7:
        Stub::SwapUInt64ArrayB(data, count);
        return;
    case 8:
        Stub::SwapUInt32ArrayC(data, count);
        return;
    case 9:
        Stub::SwapUInt64ArrayC(data, count);
        return;
    case 10:
        Endian::SwapVector3Array(data, count);
        return;
    case 0xc:
        Endian::SwapVector4Array(data, count);
        return;
    case 0xd:
        Endian::SwapVector4Array(data, count);
        return;
    case 0xf:
        Endian::SwapColorArray(data, count);
        return;
    case 0x10:
        SwapMatrix4x4fArray(data, count);
        return;
    case 0xe:
        Endian::SwapUInt32Array(data, count);
        return;
    case 0x11:
        Endian::SwapUInt32Array(data, count * 2);
        return;
    }
    return;
}
}

namespace GraphicsStructures {
void* __cdecl GetPrimitiveMaterial(bool a, bool b, bool c);
}

// FUNCTION: 0x00555860
void* __cdecl GraphicsStructures::GetPrimitiveMaterial(bool a, bool b, bool c)
{
    static wchar_t s_materialNames[8][64] = {
        L"Primitive_D", L"Primitive", L"Primitive_WD", L"Primitive_W",
        L"PrimitiveText_D", L"PrimitiveText", L"PrimitiveText_D", L"PrimitiveText"
    };
    unsigned idx = (unsigned)(c != false);
    idx = (unsigned)(a != false) + idx * 2;
    idx = (unsigned)(b != false) + idx * 2;
    return (char*)s_materialNames + idx * 0x80;
}

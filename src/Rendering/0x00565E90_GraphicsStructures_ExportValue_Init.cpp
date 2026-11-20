// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: bytes all match as a void member function (Init2 shape: Init(source); unk18=unk1C=-1; name=name; four float copies via fld/fstp). Only issue is the name: the address library calls 0x565E90 ExportValue::ExportValue, and a constructor with the same body gives 2 extra bytes (a trailing 'mov eax,esi' that ctors return this with). So the real function is probably not a plain ctor in source, or the ctor's returned-this shape differs; unsolved. Also the callee 0x565A50 is named ExportValue::ExportValue in the library but is used as a one-arg Init(float*) (its declaration here is named Init; checker flags 'WRONG'). Suspect NAME: 0x565A50 may be a ctor overload or the library name for 0x565A50 may need checking. Checks used: 4.
namespace GraphicsStructures {
class ExportValue {
public:
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float w;                // +0x0C
    int pad1[2];            // +0x10
    int unk18;
    int unk1C;
    wchar_t* name;          // +0x20
    void Init(float* source);
    void Init2(float* source, wchar_t* name);
};
}

// FUNCTION: 0x00565E90
void GraphicsStructures::ExportValue::Init2(float* source, wchar_t* name)
{
    Init(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    x = source[0];
    y = source[1];
    z = source[2];
    w = source[3];
}

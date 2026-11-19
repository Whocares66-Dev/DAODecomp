void* __cdecl operator_new(unsigned int size);

namespace NXU {

class TiXmlText {
public:
    TiXmlText(const char* s);
    void CopyTo(TiXmlText* target) const;
    TiXmlText* Clone() const;
    char pad0[0x30];
};

// FUNCTION: 0x008D7780
TiXmlText* TiXmlText::Clone() const
{
    TiXmlText* clone = new TiXmlText("");
    if (clone == 0) {
        return 0;
    }
    CopyTo(clone);
    return clone;
}

}

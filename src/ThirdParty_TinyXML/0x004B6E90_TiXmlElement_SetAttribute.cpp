// Candidate for 0x004B6E90 TiXmlElement::SetAttribute. Check: python
// tools/daocheck.py <this file>

// Formats an int with "%d" into a 64-byte buffer, then sets the attribute from
// the text.
class TiXmlElement
{
  public:
    void SetAttribute(const char *name, const char *value);
    void SetAttribute(const char *name, int value);
};

int FUN_004B5940(char *buf, unsigned int size, const char *fmt, ...);

// FUNCTION: 0x004B6E90
void TiXmlElement::SetAttribute(const char *name, int value)
{
    char buf[0x40];
    FUN_004B5940(buf, 0x40, "%d", value);
    SetAttribute(name, buf);
}

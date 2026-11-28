class TiXmlElement
{
  public:
    const char *Attribute(const char *name);
    const char *Attribute(const char *name, int *value);
};
int __cdecl atoi(const char *string);

// FUNCTION: 0x004B5DA0
const char *TiXmlElement::Attribute(const char *name, int *value)
{
    const char *string = Attribute(name);
    if (value)
    {
        if (string)
        {
            *value = atoi(string);
            return string;
        }
        *value = 0;
    }
    return string;
}

// Candidate for 0x008528C0 XML_GetSpecifiedAttributeCount. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

struct XML_Parser
{
    char pad[0x17c];
    int specifiedAttributeCount;
};

// FUNCTION: 0x008528C0
int XML_GetSpecifiedAttributeCount(XML_Parser *parser)
{
    return parser->specifiedAttributeCount;
}

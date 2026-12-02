struct XML_ParserStruct
{
    int pad[15];
    void *characterDataHandler;
    char pad1[0x11c - 0x40];
    int errorCode;
    char pad2[0x17c - 0x120];
    int specifiedAttributeCount;
};
typedef XML_ParserStruct XML_Parser;

struct Parser
{
    char pad[0x118];
    int(__cdecl *processor)(Parser *, const char *, const char *, const char **);
};
int __fastcall initializeEncoding(Parser *);
int __cdecl prologProcessor(Parser *, const char *, const char *, const char **);

// From src/ThirdParty_expat/0x008528C0_XML_GetSpecifiedAttributeCount.cpp
// FUNCTION: 0x008528C0
int XML_GetSpecifiedAttributeCount(XML_Parser *parser)
{
    return parser->specifiedAttributeCount;
}

// From src/ThirdParty_expat/0x008528F0_XML_SetCharacterDataHandler.cpp
// FUNCTION: 0x008528F0
void __cdecl XML_SetCharacterDataHandler(XML_ParserStruct *parser, void *handler)
{
    parser->characterDataHandler = handler;
}

// From src/ThirdParty_expat/0x00852E20_XML_GetErrorCode.cpp
// FUNCTION: 0x00852E20
int __cdecl XML_GetErrorCode(XML_ParserStruct *parser)
{
    return parser->errorCode;
}

// From src/ThirdParty_expat/0x00853420_hashTableIterInit.cpp
// FUNCTION: 0x00853420
void __fastcall hashTableIterInit(unsigned *table, unsigned *iter)
{
    unsigned first = table[0];
    iter[0] = first;
    iter[1] = first + table[2] * 4;
}

// From src/ThirdParty_expat/0x00853E80_prologInitProcessor.cpp
// FUNCTION: 0x00853E80
int __cdecl prologInitProcessor(Parser *parser, const char *s, const char *end, const char **nextPtr)
{
    int result = initializeEncoding(parser);
    if (result == 0)
    {
        parser->processor = prologProcessor;
        result = prologProcessor(parser, s, end, nextPtr);
    }
    return result;
}

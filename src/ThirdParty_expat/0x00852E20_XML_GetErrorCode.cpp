struct XML_ParserStruct
{
    int pad[0x11c / 4];
    int errorCode;
};

// FUNCTION: 0x00852E20
int __cdecl XML_GetErrorCode(XML_ParserStruct *parser)
{
    return parser->errorCode;
}

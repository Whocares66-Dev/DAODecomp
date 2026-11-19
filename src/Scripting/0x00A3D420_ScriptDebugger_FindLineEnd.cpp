class ScriptDebugger {
public:
    static char* __stdcall FindLineEnd(char* text, unsigned int length, unsigned int pos, unsigned int* outNext, int skipTerminator);
};

// FUNCTION: 0x00A3D420
char* __stdcall ScriptDebugger::FindLineEnd(char* text, unsigned int length, unsigned int pos, unsigned int* outNext, int skipTerminator)
{
    char* p = text + pos;
    while (pos < length && *p != '\n' && *p != '\r') {
        ++pos;
        ++p;
    }
    if (skipTerminator == 1 && pos < length) {
        if (*p == '\n') {
            ++pos;
            ++p;
            if (pos >= length) goto done;
            if (*p != '\r') goto done;
        } else {
            if (*p != '\r') goto done;
            ++pos;
            ++p;
            if (pos >= length) goto done;
            if (*p != '\n') goto done;
        }
        ++p;
        ++pos;
    }
done:
    *outNext = pos;
    return p;
}

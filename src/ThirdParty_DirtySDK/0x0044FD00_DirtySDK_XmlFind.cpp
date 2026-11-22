namespace DirtySDK {
const char* XmlSkip(const char*);
// FUNCTION: 0x0044FD00
const char* XmlFind(const char* xml, const char* path)
{
    const char* result = 0;
    if (!xml || !*xml) return 0;
    if (!path || !*path) return 0;
    if (*path == '.' && *xml == '<') { ++path; ++xml; }
    if (xml) do {
        while (*xml != '<' && *xml) ++xml;
        if (*xml == '<' && xml[1] == '?') { xml = XmlSkip(xml); continue; }
        if (*xml == '<' && xml[1] == '!') { xml = XmlSkip(xml); continue; }
        if (*xml == '<' && xml[1] == '/') break;
        if (*xml) ++xml;
        int j = 0, i = 0;
        while (xml[i] && path[j]) {
            if (path[j] == '%' && path[j+1] == '*') {
                j += 2;
                while (xml[i] && xml[i] != path[j]) ++i;
            } else if (xml[i] != path[j]) break;
            ++i; ++j;
        }
        unsigned char ch = xml[i];
        if (!ch) break;
        if (ch <= ' ' || ch == '>' || ch == '/') {
            if (!path[j]) {
                result = xml - 1;
                if (!path[j]) break;
            } else if (path[j] == '.' && ch != '/') {
                while (*xml && *xml != '>') ++xml;
                if (!path[j+1]) {
                    result = *xml ? xml+1 : 0;
                } else if (*xml) result = XmlFind(xml+1, path+j+1);
                break;
            }
        }
        xml = XmlSkip(xml - 1);
    } while (xml);
    return result;
}
}

namespace DirtySDK {
unsigned char* XmlSkip(unsigned char*);
// FUNCTION: 0x0044FEC0
unsigned char* XmlNext(unsigned char* p) {
    while (*p && *p != '<') ++p;
    unsigned char* q = XmlSkip(p);
    while (q) {
            while (*q && *q != '<') ++q;
            int i = 0;
            while (q[i] > ' ' && q[i] != '>' && p[i] > ' ' && p[i] != '>' && q[i] == p[i]) ++i;
            if ((q[i] <= ' ' || q[i] == '>') && (p[i] <= ' ' || p[i] == '>')) break;
            q = XmlSkip(q);

    }
    return q;
}
}



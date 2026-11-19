namespace std {
template<class C> struct char_traits { };
template<class C> class basic_filebuf {
public:
    void* close();
    int pad[0x10];
};
class ios_base {
public:
    virtual void vf00(int flag);
    virtual ~ios_base();
    void clear(unsigned int state, bool reraise);
    int pad4;
    unsigned int rdstate;
    int pad[7];
    int field28;
};
template<class C, class T> class basic_ostream : public virtual ios_base {
public:
    virtual ~basic_ostream();
};
template<class C, class T> class basic_ofstream : public basic_ostream<C, T> {
public:
    basic_filebuf<C> fb;
};
template<class C, class T> void* operator<<(basic_ostream<C, T>& os, const C* text);
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    void CloseMeshXml(void* stream);
};
}

// FUNCTION: 0x00579300
void GraphicsStructures::GraphicsStructuresManager::CloseMeshXml(void* stream)
{
    std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >* s = (std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >*)stream;
    if (s != 0) {
        std::operator<<(*s, L"</ModelMeshData>");
        void* r = s->fb.close();
        if (r == 0) {
            std::ios_base* p = s;
            unsigned int st = p->rdstate | 2;
            if (p->field28 == 0) {
                st |= 4;
            }
            p->clear(st, false);
        }
        s->vf00(1);
    }
}

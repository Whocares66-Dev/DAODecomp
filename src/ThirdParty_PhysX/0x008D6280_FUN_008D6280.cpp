// Candidate for 0x004980A0 TiXmlString::~TiXmlString.

void __cdecl Free(void* p);

class TiXmlString {
public:
    ~TiXmlString();
    static char nullrep_[12];
    char* rep_;
};

// FUNCTION: 0x008D6280
TiXmlString::~TiXmlString() {
    if (rep_ != nullrep_) {
        Free(rep_);
    }
}

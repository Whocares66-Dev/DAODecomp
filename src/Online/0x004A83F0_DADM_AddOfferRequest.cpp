namespace std {
class wstring {
public:
    ~wstring() throw();
    int unk[5];
};

template<class T>
class vector {
public:
    void _Tidy() throw();
    int unk[4];
};

template<class T>
class deque {
public:
    ~deque() throw();
    int unk[9];
};
}

class DADM : public std::wstring {
public:
    ~DADM() throw();
    bool QueueDownloadRequest(void*s1, void*s2, void*s3, void*s4, bool flag);
    void * AddMessageEntry(int requestId, void*s1, void*s2, void*s3, int kind);
    bool AddOfferRequest(void*s1, void*s2, void*s3, void*s4, bool flag);
    int pad0[(0x168 - 0x14) / 4];
    std::deque<unsigned int> queue;  // +0x168
    std::vector<void*> listA; // +0x18c
    std::vector<void*> listB; // +0x19c
    std::vector<void*> listC; // +0x1ac
};

// FUNCTION: 0x004A83F0
bool DADM::AddOfferRequest(void*s1, void*s2, void*s3, void*s4, bool flag)
{
    AddMessageEntry(-1, s1, s2, s3, flag ? 3 : 1);
    return QueueDownloadRequest(s1, s2, s3, s4, flag);
}

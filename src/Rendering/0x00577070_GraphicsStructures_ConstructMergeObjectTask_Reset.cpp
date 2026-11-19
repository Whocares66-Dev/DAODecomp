namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
private:
    int pad[7];
};

template<class T>
class vector {
public:
    ~vector();
private:
    int pad[3];
};
}

namespace ECBase {
class ECString {
public:
    ECString();
    ~ECString();
private:
    int pad[1];
};

template<class T>
class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
private:
    int pad[4];
};
}

namespace GraphicsStructures {
class ConstructMergeObjectTask {
public:
    void Reset(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames,
               const std::wstring& name, int limit, int pool, int w0, int w1, int w2);
private:
    int pad0[7];
    void* unk1C;
    ECBase::ECDynArray<ECBase::ECString>* unk20;
    std::wstring name;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
};
}

// FUNCTION: 0x00577070
void GraphicsStructures::ConstructMergeObjectTask::Reset(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames,
                                                         const std::wstring& nameArg, int limit, int pool, int w0, int w1, int w2)
{
    unk1C = event;
    if (unk20 != 0) {
        delete (std::vector<std::wstring>*)unk20;
        unk20 = 0;
    }
    unk20 = new ECBase::ECDynArray<ECBase::ECString>(partNames);
    name = nameArg;
    unk4C = limit;
    unk50 = pool;
    unk40 = w0;
    unk44 = w1;
    unk48 = w2;
}

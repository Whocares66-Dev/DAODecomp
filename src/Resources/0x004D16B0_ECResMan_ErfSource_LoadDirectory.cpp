namespace Math {
class CollisionOutputParameter;
}

namespace std {
template<class T> class vector {
public:
    bool empty();
};
}

namespace ECFileAccess {
class FileAccess {
public:
    unsigned long Seek(unsigned char origin, long distance, long distanceHigh);
};
}

extern unsigned char DAT_00AF0460;

namespace ECResMan {

class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    void NotifySourceListeners(int event, void* source);
    void UnindexSourceByType(void* source);
    void IndexSourceByType(void* source);
};

ResMan* Manager();

class ErfSource {
public:
    bool ReadHeader(unsigned int* outCount, unsigned int* outUnused, unsigned short* outFlags);
    bool ReadDirectory(unsigned int count, int unread);
    bool LoadDirectory();
    char pad0[0xb8];
    ECFileAccess::FileAccess* file;
    std::vector<Math::CollisionOutputParameter> outputs;
};

}

// FUNCTION: 0x004D16B0
bool ECResMan::ErfSource::LoadDirectory()
{
    bool result = false;
    if (outputs.empty()) {
        unsigned int count = 0;
        unsigned int unused = 0;
        unsigned int flags = 0;
        ResMan* mgr = Manager();
        if (mgr->Lock(0)) {
            if (file != 0) {
                if (file->Seek(DAT_00AF0460, 0, 0) == 0) {
                    if (ReadHeader(&count, &unused, (unsigned short*)&flags) == 1) {
                        result = ReadDirectory(count, 0);
                    }
                }
            }
            mgr->UnindexSourceByType(this);
            mgr->IndexSourceByType(this);
            mgr->NotifySourceListeners(0, this);
            mgr->Unlock();
        }
    }
    return result;
}

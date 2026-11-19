// Candidate for 0x00A428F0 CNetLayerWindow::~CNetLayerWindow.

namespace std {
template<class T> struct list {
    int pad[4];
    ~list() throw();
};
}

class CNetLayerWindow {
public:
    int unk0;
    int pad0[0x58];
    std::list<int> primaryQueue;
    std::list<int> secondaryQueue;
    std::list<int> unk184;
    std::list<int> unk194;
    void ReleaseAllFrames();
    ~CNetLayerWindow();
};

// FUNCTION: 0x00A428F0
CNetLayerWindow::~CNetLayerWindow()
{
    ReleaseAllFrames();
    unk0 = 0;
}

// Candidate for 0x00519AA0 GuiMovie::QueueTokenValue.

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring* o);
};

template<class T>
struct vector {
    int pad[4];
    int VectorIndexOf(unsigned int* value);
    void push_back(const T* value);
    wstring* VectorAtOrEmpty(unsigned int index);
};
}

class GuiMovie {
public:
    int pad0[0xa4 / 4];
    std::vector<unsigned int> pendingTokenIds;
    std::vector<std::wstring> pendingTokenValues;
    void QueueTokenValue(unsigned int id, std::wstring* value);
};

// FUNCTION: 0x00519AA0
void GuiMovie::QueueTokenValue(unsigned int id, std::wstring* value) {
    int index = pendingTokenIds.VectorIndexOf(&id);
    if (index == -1) {
        pendingTokenIds.push_back(&id);
        pendingTokenValues.push_back(value);
        return;
    }
    pendingTokenValues.VectorAtOrEmpty(index)->operator=(value);
}

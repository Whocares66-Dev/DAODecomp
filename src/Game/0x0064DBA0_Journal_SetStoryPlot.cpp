namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& other);
    ~wstring();
};
}

class Journal {
public:
    int pad0[0x1cc / 4];
    std::wstring storyPlot;
    void SetStoryPlot(std::wstring w0);
};

// FUNCTION: 0x0064DBA0
void Journal::SetStoryPlot(std::wstring w0) {
    storyPlot.operator=(w0);
}

namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& source);
};
}

class Journal {
public:
    int pad0[0x1cc / 4];
    std::wstring storyPlot;
    std::wstring GetStoryPlotResRef();
};

// FUNCTION: 0x0075BC10
std::wstring Journal::GetStoryPlotResRef() {
    volatile int unused = 0;
    return storyPlot;
}

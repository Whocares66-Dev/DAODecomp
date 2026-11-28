namespace ATL
{
extern unsigned int(__stdcall *g_pfnGetConversionACP)();
template <int N> class CW2AEX
{
  public:
    CW2AEX(const char *, unsigned int);
};
template <int N> class CA2WEX
{
  public:
    wchar_t *psz;
    wchar_t buf[N / 2];
    CA2WEX(const char *s);
};
// FUNCTION: 0x00479760
template <int N> CA2WEX<N>::CA2WEX(const char *s)
{
    psz = buf;
    unsigned int cp = g_pfnGetConversionACP();
    ((CW2AEX<N> *)this)->CW2AEX<N>::CW2AEX(s, cp);
}
template class CA2WEX<128>;
} // namespace ATL

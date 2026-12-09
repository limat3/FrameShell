// The colour themes, shared by the bar (colours and glass tint) and the settings window (the gallery).
// group: 0 classic, 1 macOS, 2 pleasant. tint: the glass tint that suits it when a glass effect is on.
struct Thm { PCWSTR id, name; int group; unsigned bg, accent, text; int tint; };
static const Thm kThemes[] = {
    // classic
    {L"catppuccin", L"Catppuccin", 0, 0x11111b, 0x89b4fa, 0xcdd6f4, 85}, {L"nord", L"Nord", 0, 0x2e3440, 0x88c0d0, 0xeceff4, 85},
    {L"gruvbox", L"Gruvbox", 0, 0x282828, 0xfabd2f, 0xebdbb2, 85}, {L"dracula", L"Dracula", 0, 0x282a36, 0xbd93f9, 0xf8f8f2, 85},
    {L"tokyonight", L"Tokyo Night", 0, 0x1a1b26, 0x7aa2f7, 0xc0caf5, 85}, {L"rosepine", L"Rose Pine", 0, 0x191724, 0xc4a7e7, 0xe0def4, 85},
    {L"light", L"Light", 0, 0xeff1f5, 0x1e66f5, 0x4c4f69, 70},
    // macOS: the system light and dark, then the eight accent colours on each, then the older looks
    {L"macos-dark", L"macOS Dark", 1, 0x1c1c1e, 0x0a84ff, 0xf5f5f7, 95}, {L"macos-light", L"macOS Light", 1, 0xf2f2f7, 0x007aff, 0x1d1d1f, 80},
    {L"macd-blue", L"Dark Blue", 1, 0x1c1c1e, 0x0a84ff, 0xf5f5f7, 95}, {L"macd-purple", L"Dark Purple", 1, 0x1c1c1e, 0xbf5af2, 0xf5f5f7, 95},
    {L"macd-pink", L"Dark Pink", 1, 0x1c1c1e, 0xff375f, 0xf5f5f7, 95}, {L"macd-red", L"Dark Red", 1, 0x1c1c1e, 0xff453a, 0xf5f5f7, 95},
    {L"macd-orange", L"Dark Orange", 1, 0x1c1c1e, 0xff9f0a, 0xf5f5f7, 95}, {L"macd-yellow", L"Dark Yellow", 1, 0x1c1c1e, 0xffd60a, 0xf5f5f7, 95},
    {L"macd-green", L"Dark Green", 1, 0x1c1c1e, 0x30d158, 0xf5f5f7, 95}, {L"macd-graphite", L"Dark Graphite", 1, 0x1c1c1e, 0x98989d, 0xf5f5f7, 95},
    {L"macl-blue", L"Light Blue", 1, 0xf2f2f7, 0x007aff, 0x1d1d1f, 80}, {L"macl-purple", L"Light Purple", 1, 0xf2f2f7, 0xaf52de, 0x1d1d1f, 80},
    {L"macl-pink", L"Light Pink", 1, 0xf2f2f7, 0xff2d55, 0x1d1d1f, 80}, {L"macl-red", L"Light Red", 1, 0xf2f2f7, 0xff3b30, 0x1d1d1f, 80},
    {L"macl-orange", L"Light Orange", 1, 0xf2f2f7, 0xff9500, 0x1d1d1f, 80}, {L"macl-yellow", L"Light Yellow", 1, 0xf2f2f7, 0xe6a800, 0x1d1d1f, 80},
    {L"macl-green", L"Light Green", 1, 0xf2f2f7, 0x34c759, 0x1d1d1f, 80}, {L"macl-graphite", L"Light Graphite", 1, 0xf2f2f7, 0x8e8e93, 0x1d1d1f, 80},
    {L"aqua", L"Aqua", 1, 0xe8ecf3, 0x3b99fc, 0x222222, 70}, {L"bigsur", L"Big Sur", 1, 0x1e1b2e, 0xff7eb3, 0xf2f2f7, 90},
    {L"bigsur-light", L"Big Sur Light", 1, 0xf5f0fa, 0xff9f5a, 0x2a2438, 75},
    // pleasant
    {L"pastel-cream", L"Cream", 2, 0xfdf6ec, 0xff9aa2, 0x4a4453, 65}, {L"pastel-lavender", L"Lavender", 2, 0xf3effa, 0xa29bfe, 0x3d3a50, 65},
    {L"pastel-mint", L"Mint", 2, 0xeefaf4, 0x55c9a1, 0x2f4a42, 65}, {L"pastel-peach", L"Peach", 2, 0xfff1e8, 0xff8c69, 0x5a3a2e, 65},
    {L"ocean", L"Ocean", 2, 0x0b2b3a, 0x2ec4b6, 0xd8f3ef, 88}, {L"deepsea", L"Deep Sea", 2, 0x0a1f44, 0x4cc9f0, 0xe0f4ff, 88},
    {L"forest", L"Forest", 2, 0x1c2b22, 0x8bc34a, 0xe4efe0, 88}, {L"wood", L"Wood", 2, 0x2b241c, 0xd4a373, 0xf1e8dc, 88},
    {L"sunset", L"Sunset", 2, 0x2a1520, 0xff7e5f, 0xffe9dc, 88}, {L"aurora", L"Aurora", 2, 0x12122b, 0x72efdd, 0xe8e8ff, 88},
    {L"mono-dark", L"Mono Dark", 2, 0x000000, 0xffffff, 0xe6e6e6, 92}, {L"mono-light", L"Mono Light", 2, 0xffffff, 0x111111, 0x111111, 60},
    {L"midnight", L"Midnight", 2, 0x0d1330, 0xf5c542, 0xe8ecff, 90},
};

// Legends of WrestleMania's textures with Xbox buttons, and where the buttons are on them: read by
// pad_icons.cpp (inside its namespace, after the types). Hashes: the FNV-1a 64 of the base level as
// stored on the disc and with its 16-bit words swapped.

// The fonts' icon page, 256 x 512: the same one in every font of fontHD.pac and in the loading
// screens' font (LoadHD.pac). Its buttons are where SvR 2009's are.
constexpr uint64_t kPageHashes[] = {0x136375C09B500DABull, 0x30E5C76E924453BBull};

// The places of the Xbox buttons on the page (x, y, width, height), from the fonts' icon glyphs;
// tools/pad_icons/make_playstation_icons.ps1 draws the PlayStation ones in the same places
// (playstation.png).
constexpr Cell kCells[] = {
    {0, 0, 64, 52},    {64, 0, 64, 52},    {128, 0, 64, 52},   {192, 0, 64, 52},   // X Y B A
    {0, 56, 64, 52},   {64, 56, 64, 52},   {128, 56, 64, 52},  {66, 336, 64, 52},  // sticks
    {0, 224, 76, 52},  {76, 224, 76, 52},  {152, 224, 96, 52},                      // LB RB Back
    {0, 280, 76, 52},  {76, 280, 76, 52},  {152, 280, 96, 52},                      // LT RT Start
};

// The main menus' font's own page, 512 x 512 (fontHD.pac FNTM): its left half is the page above
// again; on the right are the sticks with arrows (three columns 84 apart, six rows 76 apart: LS, then
// RS). Their "LS" / "RS" get a stick top with PlayStation's L / R laid over them; the arrows stay.
constexpr uint64_t kBigPageHashes[] = {0xCEB60E6317E48F27ull, 0x833DBAE056FC49B3ull};
constexpr Cell kStickLabels[] = {
    {279, 19, 36, 35},  {363, 19, 36, 35},  {447, 19, 36, 35},   // LS
    {279, 95, 36, 35},  {363, 95, 36, 35},  {447, 95, 36, 35},
    {279, 171, 36, 35}, {363, 171, 36, 35}, {447, 171, 36, 35},
    {279, 247, 36, 35}, {363, 247, 36, 35}, {447, 247, 36, 35},  // RS
    {279, 323, 36, 35}, {363, 323, 36, 35}, {447, 323, 36, 35},
    {279, 399, 36, 35}, {363, 399, 36, 35}, {447, 399, 36, 35},
};

// The button of each place, for the keyboard's keys (key_glyphs.h).
constexpr Btn kCellKeys[] = {
    Square, Triangle, Circle, Cross, LStick, RStick, R3, L3, L1, R1, Select, L2, R2, Start,
};
constexpr Btn kStickLabelKeys[] = {
    LStick, LStick, LStick, LStick, LStick, LStick, LStick, LStick, LStick,
    RStick, RStick, RStick, RStick, RStick, RStick, RStick, RStick, RStick,
};

constexpr Page kPages[] = {
    {256, 512, kPageHashes, "playstation", kCells, {}, kCellKeys},
    {512, 512, kBigPageHashes, "playstation_512", kCells, kStickLabels, kCellKeys,
     kStickLabelKeys},
};

// Pictures of their own, replaced whole by the drawing of the same size: Create-a-Superstar's RB
// and X buttons (menuHD.pac CAS_button01/02) and the controller picture and its silhouette
// (ScrLayHD.pac contro_01/02).
constexpr Whole kWhole[] = {
    {64, 64, {0x13A380FF106D297Eull, 0xB2947530CA7DECF8ull}, "cas_r1", R1},
    {64, 64, {0x5671CA293600785Full, 0x4EAACC4B7A93E49Bull}, "cas_square", Square},
    {128, 128, {0xB0D8BCB7D1084377ull, 0x341F667D41E6D96Bull}, "controller"},
    {128, 128, {0x0BEBB17435AF9450ull, 0xD2F34FD4442089BAull}, "controller_shadow"},
};

// The match's own button pictures (game2dHD.pac): one per language where the text differs (GA2D
// English, GF2D French, GG2D German, GI2D Italian, GS2D Spanish, GJ2D Japanese). Buttons fill their
// place: the game stores some squeezed, to be drawn the other way.
constexpr Prompt kPrompts[] = {
    // BASE/0/1/0:
    {256, 32, {0xFB9E3FDBA9CA8372ull, 0xDD72CBBFA6ABE66Cull}, "B + B prompt",  // English
     {{19, 0, 35, 32, Circle, true}, {57, 0, 34, 32, Circle, true}}},
    {256, 32, {0x97340BFAB440EB6Aull, 0x8495A453E6E5D5B4ull}, "B + B prompt",  // French
     {{8, 0, 35, 32, Circle, true}, {45, 0, 35, 32, Circle, true}}},
    {256, 32, {0x560E2ED2526E8A3Dull, 0xFBCA829E5140FED1ull}, "B + B prompt",  // German
     {{181, 0, 34, 32, Circle, true}, {218, 0, 35, 32, Circle, true}}},
    {256, 32, {0x6E915B343415DA5Full, 0xEF08E17D61D3CB77ull}, "B + B prompt",  // Italian
     {{1, 0, 34, 32, Circle, true}, {38, 0, 35, 32, Circle, true}}},
    {256, 32, {0x964CAC9DD536BE21ull, 0x087C5FABAD2B7AD5ull}, "B + B prompt",  // Japanese
     {{2, 0, 35, 32, Circle, true}, {40, 0, 34, 32, Circle, true}}},
    {256, 32, {0x08AFF0E1BC0AC48Bull, 0x177E9F5F157D097Bull}, "B + B prompt",  // Spanish
     {{8, 0, 35, 32, Circle, true}, {45, 0, 35, 32, Circle, true}}},
    // BASE/0/4/0:
    {256, 32, {0x9002A7FE515C2C0Eull, 0x59F36AA63AD50CB8ull}, "X + A prompt",  // English, French
     {{21, 0, 35, 32, Square, true}, {87, 0, 34, 32, Cross, true}}},
    {256, 32, {0xA753794E248C8F68ull, 0x612916F147DBEE9Aull}, "X + A prompt",  // German
     {{138, 0, 35, 32, Square, true}, {203, 0, 34, 32, Cross, true}}},
    {256, 32, {0x429930C995435519ull, 0x22FC90C10C55FC75ull}, "X + A prompt",  // Italian
     {{0, 0, 35, 32, Square, true}, {55, 0, 34, 32, Cross, true}}},
    {256, 32, {0xB7D7C488EEB36699ull, 0x52DC9138828E0EA5ull}, "X + A prompt",  // Japanese
     {{13, 0, 35, 32, Square, true}, {73, 0, 34, 32, Cross, true}}},
    {256, 32, {0x81E19BBD996A414Aull, 0xD07AB722616CA628ull}, "X + A prompt",  // Spanish
     {{29, 0, 35, 32, Square, true}, {94, 0, 34, 32, Cross, true}}},
    // BASE/0/5/0:
    {256, 32, {0x88D3D268078DD772ull, 0x81EE267E580ACA5Cull}, "A prompt",  // English
     {{23, 0, 34, 32, Cross, true}}},
    {300, 40, {0xA2CFE50A80A5227Cull, 0xC17473285DCB8022ull}, "A prompt",  // French
     {{12, 0, 39, 40, Cross, true}}},
    {256, 32, {0xB8C2C748D29BE2D8ull, 0xF9B72E364EDCD822ull}, "A prompt",  // German
     {{186, 0, 34, 32, Cross, true}}},
    {300, 32, {0xD946AB572580983Cull, 0x74F75F27E5012B62ull}, "A prompt",  // Italian
     {{34, 0, 40, 32, Cross, true}}},
    {256, 32, {0x80FC60ACABD9816Eull, 0x731176DAAAA2D784ull}, "A prompt",  // Japanese
     {{23, 0, 34, 32, Cross, true}}},
    {256, 32, {0xEB3DBBF17A8B843Dull, 0x8241918226EEAE05ull}, "A prompt",  // Spanish
     {{1, 0, 34, 32, Cross, true}}},
    // BASE/0/6/0:
    {256, 32, {0xE715ABB55CA2FBCFull, 0xA3B6D969EDA83F67ull}, "B prompt",  // English, Spanish
     {{82, 0, 40, 32, Circle, true}}},
    {256, 40, {0x3C965CFD22F22D85ull, 0x09110B37A1FFEB6Dull}, "B prompt",  // French
     {{59, 0, 39, 40, Circle, true}}},
    {256, 32, {0x9E93D27B2CFB25ABull, 0x34528CE2D2900A43ull}, "B prompt",  // German
     {{138, 0, 40, 32, Circle, true}}},
    {256, 32, {0x7FD8AEE3FF485C90ull, 0xAC0C6C7E938E5B8Aull}, "B prompt",  // Italian
     {{5, 0, 40, 32, Circle, true}}},
    {256, 32, {0x33326B3A2AD0CA26ull, 0x96B843744EF34A38ull}, "B prompt",  // Japanese
     {{34, 0, 40, 32, Circle, true}}},
    // BASE/0/8/0:
    {256, 32, {0x3987E3EA2E7DA1B0ull, 0x9191CCB29054EAB6ull}, "A prompt",  // English
     {{37, 0, 33, 32, Cross, true}}},
    {256, 32, {0x85E4212582DF3794ull, 0x93D94C09D54BAF06ull}, "A prompt",  // French
     {{10, 0, 34, 32, Cross, true}}},
    {256, 32, {0x3A3D90C06C206F19ull, 0x8DD4ADE5E01B4669ull}, "A prompt",  // German
     {{209, 0, 34, 32, Cross, true}}},
    {256, 32, {0x7BA690B6FEC368D5ull, 0x52879C1171180D01ull}, "A prompt",  // Italian
     {{48, 0, 34, 32, Cross, true}}},
    {256, 32, {0x7E4A0A7C5D282201ull, 0x478E10A88DE6A055ull}, "A prompt",  // Japanese
     {{21, 0, 34, 32, Cross, true}}},
    {256, 32, {0xB8C759528D98FBC9ull, 0xC4A775EE1A96BB01ull}, "A prompt",  // Spanish
     {{50, 0, 34, 32, Cross, true}}},
    // BASE/0/9/0:
    {256, 64, {0xDC5F42B55F52F215ull, 0xB4BD8BBA28149269ull}, "B prompt",  // English
     {{100, 0, 40, 32, Circle, true}}},
    {256, 64, {0x1496F352670721E2ull, 0x61095CBDA6A1C468ull}, "B prompt",  // French
     {{177, 0, 40, 32, Circle, true}}},
    {256, 64, {0x1DD9EABA5933657Eull, 0x745A15CE3BD83AFCull}, "B prompt",  // German
     {{171, 0, 39, 32, Circle, true}}},
    {256, 64, {0xAE1A56E25A63FB5Full, 0x5444A3CBC0333D47ull}, "B prompt",  // Italian
     {{201, 0, 40, 32, Circle, true}}},
    {256, 64, {0x1D41E721F1FAE36Eull, 0x43CBF41892AE6350ull}, "B prompt",  // Japanese
     {{61, 0, 40, 32, Circle, true}}},
    {256, 64, {0x5A7A195D920DDAF7ull, 0xBF14FE9C0419E3D7ull}, "B prompt",  // Spanish
     {{72, 32, 40, 32, Circle, true}}},
    // BASE/0/10/0:
    {256, 64, {0x60C233546ABC3DFFull, 0xADF6A2E1D85D5FF3ull}, "B prompt",  // English
     {{115, 0, 39, 32, Circle, true}}},
    {256, 64, {0x8137EAB4CFF4F759ull, 0x131C908CE0EBE465ull}, "B prompt",  // French
     {{178, 0, 40, 32, Circle, true}}},
    {256, 64, {0x19D03EB29D2F35A0ull, 0xDDB2D4FE3083F122ull}, "B prompt",  // German
     {{141, 0, 40, 32, Circle, true}}},
    {256, 64, {0xAD5D935A2AE9684Dull, 0xA6214C30FF972B8Dull}, "B prompt",  // Italian
     {{203, 0, 39, 32, Circle, true}}},
    {256, 64, {0xEE4F413DEA975439ull, 0xB992A4058B8968ADull}, "B prompt",  // Japanese
     {{95, 0, 39, 32, Circle, true}}},
    {256, 64, {0xF4451A147361151Full, 0x4033A328153B8B0Bull}, "B prompt",  // Spanish
     {{28, 30, 40, 33, Circle, true}}},
    // BASE/0/11/0:
    {256, 64, {0x034350942C17D7FCull, 0xF271665492435E0Eull}, "B prompt",  // English
     {{104, 0, 40, 32, Circle, true}}},
    {256, 80, {0xD578CD5BE9D23A8Eull, 0x373DC906B47179D8ull}, "B prompt",  // French
     {{144, 2, 40, 40, Circle, true}}},
    {256, 64, {0x04FD30BB5948B4DEull, 0xF6D4F8E28DC39624ull}, "B prompt",  // German
     {{159, 0, 39, 32, Circle, true}}},
    {256, 64, {0x98A11B65A8A8296Aull, 0x85E756101496DC9Cull}, "B prompt",  // Italian
     {{202, 0, 40, 32, Circle, true}}},
    {256, 64, {0xA5EAFA9F97AE3AF1ull, 0x55F6EBDF6E22F7C5ull}, "B prompt",  // Japanese
     {{66, 1, 40, 33, Circle, true}}},
    {256, 64, {0x11F7398B15E5C8CCull, 0x7065C0BF133406A6ull}, "B prompt",  // Spanish
     {{212, 0, 40, 32, Circle, true}}},
    // BASE/0/21/0:
    {256, 32, {0xF218C335A7346D4Dull, 0xF36B26F52399DFFDull}, "B prompt",  // English
     {{71, 0, 35, 32, Circle, true}}},
    {256, 32, {0x5644E952FD47A13Cull, 0x63C2FFD1ECE85CBAull}, "B prompt",  // French
     {{48, 0, 35, 32, Circle, true}}},
    {256, 32, {0xA5DDF0311EE3F94Aull, 0xA24C9683BD181F9Cull}, "B prompt",  // German
     {{153, 0, 35, 32, Circle, true}}},
    {256, 32, {0xB9E2B27359B52F31ull, 0xD14A433873DA12E1ull}, "B prompt",  // Italian
     {{81, 0, 35, 32, Circle, true}}},
    {256, 32, {0x413208DBD9FF0AFEull, 0x5902D270B8DBC0B8ull}, "B prompt",  // Japanese
     {{78, 0, 35, 32, Circle, true}}},
    {256, 32, {0xC4902C9E37B513B3ull, 0x8A8BB2086927062Full}, "B prompt",  // Spanish
     {{65, 0, 35, 32, Circle, true}}},
    // BASE/0/27/0:
    {64, 64, {0xD486E6D575F2D7B7ull, 0xD3FAD0AA19E435DBull}, "Y prompt",  // English, French, German, Italian, Japanese, Spanish
     {{9, 8, 47, 48, Triangle, true}}},
    // BASE/0/27/1:
    {64, 64, {0x774165BE24F4799Dull, 0xB8226DB14388EC75ull}, "A prompt",  // English, French, German, Italian, Japanese, Spanish
     {{9, 9, 46, 47, Cross, true}}},
    // BASE/0/27/2:
    {64, 64, {0x5B6D6EBEDCE7054Full, 0xF061D0402FB78C2Full}, "B prompt",  // English, French, German, Italian, Japanese, Spanish
     {{9, 8, 47, 48, Circle, true}}},
    // BASE/0/27/3:
    {64, 64, {0x7596E202604A4FB1ull, 0x982C53162764F231ull}, "X prompt",  // English, French, German, Italian, Japanese, Spanish
     {{9, 9, 47, 47, Square, true}}},
    // BASE/8/0/0:
    {256, 64, {0xA77D79A2B3AACA1Eull, 0x641FFB24783DFAB4ull}, "B prompt",  // English
     {{80, 0, 40, 32, Circle, true}}},
    {256, 64, {0x4645B8EE71D921D9ull, 0x5B7223D184B3E9C9ull}, "B prompt",  // French
     {{178, 0, 40, 32, Circle, true}}},
    {256, 64, {0xD676ABB552358400ull, 0x9CC93E1AB115828Eull}, "B prompt",  // German
     {{168, 0, 40, 32, Circle, true}}},
    {256, 64, {0xFC0D5844B056A937ull, 0xE4F4E05A3B1E73DFull}, "B prompt",  // Italian
     {{202, 0, 40, 32, Circle, true}}},
    {256, 80, {0x6EF0A9D5506C86B6ull, 0x6C1B95786D48F780ull}, "B prompt",  // Japanese
     {{65, 0, 40, 40, Circle, true}}},
    {256, 64, {0x9D39D9B7E0CA47F4ull, 0x6FC24E2E6ACCC906ull}, "B prompt",  // Spanish
     {{47, 32, 39, 32, Circle, true}}},
    // BASE/13/2/0:
    {256, 32, {0xFA2AD9DA2546D40Bull, 0x7372816C0C74F18Full}, "A prompt",  // English, Japanese
     {{37, 0, 39, 32, Cross, true}}},
    {256, 32, {0x73D3D111B22D6CD9ull, 0x2870E7447AAA5395ull}, "A prompt",  // French
     {{45, 0, 39, 32, Cross, true}}},
    {256, 32, {0xAC81666907AB6B33ull, 0x9C145003D8FA716Bull}, "A prompt",  // German
     {{74, 0, 39, 32, Cross, true}}},
    {256, 32, {0x6D71549FADFFC9ADull, 0x878D54A1696993B1ull}, "A prompt",  // Italian
     {{46, 0, 40, 32, Cross, true}}},
    {256, 32, {0x2D2FD9B14CBF4DD3ull, 0x7ADE807F77E3924Bull}, "A prompt",  // Spanish
     {{42, 0, 40, 32, Cross, true}}},
    // BASE/13/3/0:
    {256, 32, {0xB1CEE96D06B93589ull, 0x71984F881CE34FD5ull}, "X prompt",  // English, Japanese
     {{36, 0, 41, 32, Square, true}}},
    {256, 32, {0x7E61040D09982066ull, 0x51F5D4AB1D7DCA10ull}, "X prompt",  // French
     {{44, 0, 41, 32, Square, true}}},
    {256, 32, {0x9D9DA851842308F2ull, 0x21278CFC7F01A3F4ull}, "X prompt",  // German
     {{73, 0, 40, 32, Square, true}}},
    {256, 32, {0xB892D99E54C9AC7Aull, 0xCE7655B1B23F02FCull}, "X prompt",  // Italian
     {{46, 0, 40, 32, Square, true}}},
    {256, 32, {0x2E59E22E6B1000C0ull, 0x16DED3D636929B1Eull}, "X prompt",  // Spanish
     {{42, 0, 40, 32, Square, true}}},
    // BASE/0/20/1, the left stick: every language.
    {64, 64, {0xA079908239D670C6ull, 0xBE559429FAEE4E84ull}, "left stick",
     {{11, 11, 42, 42, LStick, true}}},
};

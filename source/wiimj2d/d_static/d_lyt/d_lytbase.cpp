// d_lytbase.cpp
// NSMBW .text: 0x800C89A0 - 0x800C9B50

#include "d_lytbase.h"

[[nsmbw(0x800C89A0)]]
LytBase_c::LytBase_c();

/* VT+0x08 */
[[nsmbw(0x800C89F0)]]
LytBase_c::~LytBase_c();

/* VT+0x14 */
[[nsmbw(0x800C8A60)]]
bool LytBase_c::build(const char* lytName, d2d::ResAccMult_c* resAcc);

[[nsmbw(0x800C8D00)]]
bool LytBase_c::ReadResource(const char* arcName, bool param2);

[[nsmbw(0x800C8E50)]]
void LytBase_c::NPaneRegister(const char* const* paneNames, nw4r::lyt::Pane** nullPanes, int count);

[[nsmbw(0x800C8EC0)]]
void LytBase_c::WPaneRegister(
    const char* const* paneNames, nw4r::lyt::Window** windowPanes, int count
);

[[nsmbw(0x800C8F30)]]
void LytBase_c::PPaneRegister(
    const char* const* paneNames, nw4r::lyt::Picture** picturePanes, int count
);

[[nsmbw(0x800C8FA0)]]
void LytBase_c::TPaneRegister(const char* const* paneNames, LytTextBox_c** textBoxPanes, int count);

[[nsmbw(0x800C9010)]]
void LytBase_c::TPaneNameRegister(
    const char* const* paneNames, const int* msgNoLow, int msgNoHigh, int count
);

[[nsmbw(0x800C90A0)]]
void LytBase_c::AnimeResRegister(const char* const* animNames, int count);

[[nsmbw(0x800C91E0)]]
void LytBase_c::GroupRegister(const char* const* groupNames, const int* animeRes, int count);

[[nsmbw(0x800C94C0)]]
void LytBase_c::ReverseAnimeStartSetup(int group, bool param2);

[[nsmbw(0x800C93E0)]]
void LytBase_c::AnimeStartSetup(int group, bool param2);

[[nsmbw(0x800C9470)]]
void LytBase_c::LoopAnimeStartSetup(int group);

[[nsmbw(0x800C9580)]]
void LytBase_c::AnimeEndSetup(int param1);

[[nsmbw(0x800C95F0)]]
void LytBase_c::AllAnimeEndSetup();

[[nsmbw(0x800C9650)]]
void LytBase_c::AnimePlay();

[[nsmbw(0x800C9700)]]
bool LytBase_c::isAnime(int group) const;

[[nsmbw(0x800C9730)]]
bool LytBase_c::isAllAnime() const;

[[nsmbw(0x800C9A20)]]
fBase_c::PACK_RESULT_e LytBase_c::doDelete();

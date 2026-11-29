// d_CharacterChangeSelectContents.cpp
// NSMBW: 0x80772A50 - 0x80773F30

#include "d_CharacterChangeSelectContents.h"

#include "d_a_player_manager.h"
#include "d_game_common.h"
#include "d_lytbaseregistry.h"
#include "d_mj2d_game.h"
#include <algorithm>
#include <nw4r/lyt/picture.h>
#include <slu/array.hpp>
#include <variant>

[[nsmbw(0x80772A50)]]
dCharacterChangeSelectContents_c* dCharacterChangeSelectContents_c_classInit() {
    return new dCharacterChangeSelectContents_c();
}

[[nsmbw(0x80772A80)]]
dCharacterChangeSelectContents_c::dCharacterChangeSelectContents_c();

[[nsmbw(0x80772E30)]]
bool dCharacterChangeSelectContents_c::createLayout() {
    bool ret = mLayout.hasAccessor();
    if (!ret) {
        return ret;
    }

    using StringArray = const char*[];
    using IntArray    = const int[];

    mLayout.build("characterChangeSelectContents_05.brlyt", nullptr);

    mLayout.AnimeResRegister(StringArray{"characterChangeSelectContents_05_hitButton.brlan"}, 1);

    mLayout.GroupRegister(StringArray{"A00_Shine"}, IntArray{0}, 1);

    mpRootPane = mLayout.getRootPane();

    mLayout.AutoPaneRegister(mNPane);
    mLayout.AutoPaneRegister(mPPane);
    mLayout.AutoPaneRegister(mTPane);

    // Register the extra panes as well
    mLayout.AutoPaneRegister(mPPaneEx);

    return ret;
}

[[nsmbw(0x80773220)]]
void dCharacterChangeSelectContents_c::dispNextConPicture(
    Icon_e iconNext, int side
) {
    constexpr std::variant<PPane_e, PPaneEx_e> cCharaPane[][2] = {
        {P_mar_00, P_mar_01},     {P_lui_00, P_lui_01},     {P_kinoY_00, P_kinoY_01},
        {P_kinoB_00, P_kinoB_01}, {P_kco_00, P_kco_01},     {P_kcoU_00, P_kcoU_01},
        {P_kinoO_00, P_kinoO_01}, {P_kinoL_00, P_kinoL_01},
    };

    mPPane.data()[std::to_underlying(PbuttonShadow_00) + side]->SetVisible(false);

    for (const auto& v : cCharaPane) {
        const auto& pane = v[side];
        if (std::holds_alternative<PPane_e>(pane)) {
            mPPane[std::get<PPane_e>(pane)]->SetVisible(false);
        } else {
            mPPaneEx[std::get<PPaneEx_e>(pane)]->SetVisible(false);
        }
    }

    mTPane.data()[std::to_underlying(T_zanki_01) + side]->SetVisible(false);
    mTPane.data()[std::to_underlying(T_kakeru_00) + side]->SetVisible(false);

    PLAYER_TYPE_e type = dCharacterChangeSelectBase_c::getCharacterFromIcon(iconNext);

    dGameCom::LayoutDispNumber(
        daPyMng_c::mRest[type], 2, mTPane.data()[std::to_underlying(T_zanki_01) + side], false
    );

    if (static_cast<std::size_t>(+type) < std::size(cCharaPane)) {
        const auto& pane = cCharaPane[+type][side];
        if (std::holds_alternative<PPane_e>(pane)) {
            mPPane[std::get<PPane_e>(pane)]->SetVisible(true);
        } else {
            mPPaneEx[std::get<PPaneEx_e>(pane)]->SetVisible(true);
        }
    }

    if (dCharacterChangeSelectBase_c::isLockedIcon(iconNext)) {
        mPPane.data()[std::to_underlying(PbuttonShadow_00) + side]->SetVisible(true);
    }

    mTPane.data()[std::to_underlying(T_zanki_01) + side]->SetVisible(true);
    mTPane.data()[std::to_underlying(T_kakeru_00) + side]->SetVisible(true);
}

[[nsmbw(0x80773840)]]
void dCharacterChangeSelectContents_c::finalizeState_OnStageWait() {
    mLives[0] = daPyMng_c::mRest[PLAYER_TYPE_e::MARIO];
    mLives[1] = daPyMng_c::mRest[PLAYER_TYPE_e::LUIGI];
    mLives[2] = daPyMng_c::mRest[PLAYER_TYPE_e::BLUE_TOAD];
    mLives[3] = daPyMng_c::mRest[PLAYER_TYPE_e::YELLOW_TOAD];

    m0x28C    = Icon_e::ICON_NONE;
    m0x294    = Icon_e::ICON_NONE;
    m0x29E    = 0;
    m0x29F    = 0;
}

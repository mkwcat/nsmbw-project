// d_MultiCourseSelect.cpp
// NSMBW   d_bases.text:  0x80798920 - 0x8079D540

#include "d_MultiCourseSelect.h"

#include "d_a_player_manager.h"
#include "d_game_common.h"
#include "d_info.h"
#include "d_lytbaseregistry.h"
#include "d_mj2d_game.h"
#include "d_mj2d_header.h"
#include "d_save_manager.h"
#include <algorithm>

[[nsmbw(0x80798920)]]
dMultiCourseSelect_c* dMultiCourseSelect_c_classInit() {
    return new dMultiCourseSelect_c();
}

[[nsmbw(0x80798950)]]
dMultiCourseSelect_c::dMultiCourseSelect_c();

EXTERN_REPL(0x807990D0, bool dMultiCourseSelect_c::createLayout());

// Extra setup
[[nsmbw(0x807990D0)]]
bool dMultiCourseSelect_c::createLayoutExtra() {
    if (!createLayout()) {
        return false;
    }

    mLayout.NPaneRegister(
        mpNPBase, //
        {
            "N_Pbase_00",       "N_Pbase_01",       "N_Pbase_03",       "N_Pbase_02",
            "N_Pbase_04",       "N_Pbase_05",       "N_Pbase_06",       "N_Pbase_07",

            "N_1Player_Pos_00",

            "N_2PlayerPos_00",  "N_2PlayerPos_01",

            "N_3Player_Pos_00", "N_3Player_Pos_01", "N_3Player_Pos_02",

            "N_4Player_Pos_00", "N_4Player_Pos_01", "N_4Player_Pos_02", "N_4Player_Pos_03",

            "N_5Player_Pos_00", "N_5Player_Pos_01", "N_5Player_Pos_02", "N_5Player_Pos_03",
            "N_5Player_Pos_04",

            "N_6Player_Pos_00", "N_6Player_Pos_01", "N_6Player_Pos_02", "N_6Player_Pos_03",
            "N_6Player_Pos_04", "N_6Player_Pos_05",

            "N_7Player_Pos_00", "N_7Player_Pos_01", "N_7Player_Pos_02", "N_7Player_Pos_03",
            "N_7Player_Pos_04", "N_7Player_Pos_05", "N_7Player_Pos_06",

            "N_8Player_Pos_00", "N_8Player_Pos_01", "N_8Player_Pos_02", "N_8Player_Pos_03",
            "N_8Player_Pos_04", "N_8Player_Pos_05", "N_8Player_Pos_06", "N_8Player_Pos_07",
        }
    );

    mLayout.TPaneRegister(
        mpTRankStar, //
        {
            "T_rankStar_00",
            "T_rankStar_01",
            "T_rankStar_02",
            "T_rankStar_03",
            "T_rankStar_04",
            "T_rankStar_05",
            "T_rankStar_06",
            "T_rankStar_07",
        }
    );

    for (auto& base : mpNPBase) {
        base->SetVisible(dInfo_c::isGameFlag(dInfo_c::GameFlag_e::COIN_BATTLE));
    }

    return true;
}

dMultiCourseSelect_c::PANE_LIST_e dMultiCourseSelect_c::getPosPane(
    int playerCount, int player
) {
    using PaneList      = PANE_LIST_e[8][8];

    PANE_LIST_e posPane = PaneList{
        {
            PANE_LIST_e::N_1Player_Pos_00,
        },
        {
            PANE_LIST_e::N_2PlayerPos_00,
            PANE_LIST_e::N_2PlayerPos_01,
        },
        {
            PANE_LIST_e::N_3Player_Pos_00,
            PANE_LIST_e::N_3Player_Pos_01,
            PANE_LIST_e::N_3Player_Pos_02,
        },
        {
            PANE_LIST_e::N_4Player_Pos_00,
            PANE_LIST_e::N_4Player_Pos_01,
            PANE_LIST_e::N_4Player_Pos_02,
            PANE_LIST_e::N_4Player_Pos_03,
        },
        {
            PANE_LIST_e::N_5Player_Pos_00,
            PANE_LIST_e::N_5Player_Pos_01,
            PANE_LIST_e::N_5Player_Pos_02,
            PANE_LIST_e::N_5Player_Pos_03,
            PANE_LIST_e::N_5Player_Pos_04,
        },
        {
            PANE_LIST_e::N_6Player_Pos_00,
            PANE_LIST_e::N_6Player_Pos_01,
            PANE_LIST_e::N_6Player_Pos_02,
            PANE_LIST_e::N_6Player_Pos_03,
            PANE_LIST_e::N_6Player_Pos_04,
            PANE_LIST_e::N_6Player_Pos_05,
        },
        {
            PANE_LIST_e::N_7Player_Pos_00,
            PANE_LIST_e::N_7Player_Pos_01,
            PANE_LIST_e::N_7Player_Pos_02,
            PANE_LIST_e::N_7Player_Pos_03,
            PANE_LIST_e::N_7Player_Pos_04,
            PANE_LIST_e::N_7Player_Pos_05,
            PANE_LIST_e::N_7Player_Pos_06,
        },
        {
            PANE_LIST_e::N_8Player_Pos_00,
            PANE_LIST_e::N_8Player_Pos_01,
            PANE_LIST_e::N_8Player_Pos_02,
            PANE_LIST_e::N_8Player_Pos_03,
            PANE_LIST_e::N_8Player_Pos_04,
            PANE_LIST_e::N_8Player_Pos_05,
            PANE_LIST_e::N_8Player_Pos_06,
            PANE_LIST_e::N_8Player_Pos_07,
        },
    }[playerCount - 1][player];

    if (posPane == PANE_LIST_e::FIRST) {
        posPane = PANE_LIST_e::NONE;
    }

    return posPane;
}

[[nsmbw(0x80799730)]]
void dMultiCourseSelect_c::setPlayerPos() {
    int playerCount = 0;
    int playerIdx   = 0;

    // Get how many we have
    for (int type = 0; type < CHARACTER_COUNT; type++) {
        int  player   = daPyMng_c::findPlayerWithType(static_cast<PLAYER_TYPE_e>(type));
        bool isActive = dGameCom::PlayerEnterCheck(player);

        if (isActive) {
            playerCount++;
            mpNPBase[type]->SetVisible(true);
        } else {
            mpNPBase[type]->SetVisible(false);
        }
    }

    for (int type = 0; type < CHARACTER_COUNT; type++) {
        int  paneIdx  = static_cast<int>(getPosPane(playerCount, playerIdx));
        int  player   = daPyMng_c::findPlayerWithType(static_cast<PLAYER_TYPE_e>(type));
        bool isActive = dGameCom::PlayerEnterCheck(player);

        if (isActive && (paneIdx != static_cast<int>(PANE_LIST_e::NONE))) {
            playerIdx++;
            mpNPBase[type]->SetTranslate(mpNPBase[paneIdx]->GetTranslate());
        }
    }

    // New, move the guide text if we have more than 5 players
    if (playerCount > 5) {
        nw4r::lyt::Pane* N_guideViewR_00;
        mLayout.NPaneRegister(&N_guideViewR_00, {"N_guideViewR_00"});
        N_guideViewR_00->SetSRTElement(1, -212.0);
    }
}

[[nsmbw(0x80799F60)]]
void dMultiCourseSelect_c::initializeState_DispWait() {
    mLayout.AllAnimeEndSetup();
    mLayout.ReverseAnimeStartSetup(3);  // IN_ARROW_L
    mLayout.ReverseAnimeStartSetup(4);  // IN_ARROW_R
    mLayout.ReverseAnimeStartSetup(5);  // IN_ARROW_CL
    mLayout.ReverseAnimeStartSetup(6);  // IN_ARROW_CR
    mLayout.ReverseAnimeStartSetup(1);  // IN_PAUSE
    mLayout.ReverseAnimeStartSetup(0);  // IN_WINDOW
    mLayout.ReverseAnimeStartSetup(28); // TO_PAGE_NEXT
    mLayout.LoopAnimeStartSetup(30);    // LOOP_BG

    // Backup player types
    slu::array plyTypeBackup = daPyMng_c::mPlayerType;

    // Refresh save data
    auto* saveMng            = dSaveMng_c::m_instance;
    u8    slot               = saveMng->mData.mHeader.getSelectFileNo();
    saveMng->getSaveGame(slot)->initialize();
    saveMng->initLoadGame(slot);

    // Restore player types
    daPyMng_c::mPlayerType = plyTypeBackup;

    // Init favorites (dummy data that tells them to be invisible)
    for (auto& favorite : mFavorites) {
        favorite.initialize();
    }

    auto* info  = dInfo_c::m_instance;
    mCurrPage   = info->mMultiCurrPage;
    mCurrButton = info->mMultiCurrButton;

    // Populate favorites
    int           playCount;
    dMj2dHeader_c saveHeader = dSaveMng_c::m_instance->mData.mHeader;
    for (int w = 0; w < 9; w++) {
        for (int s = 0; s < 38; s++) {
            auto world = static_cast<WORLD_e>(w);
            auto stage = static_cast<STAGE_e>(s);
            if (dInfo_c::isGameFlag(dInfo_c::GameFlag_e::COIN_BATTLE)) {
                playCount = saveHeader.getPlayCountCoinBattle(world, stage);
            } else {
                playCount = saveHeader.getPlayCountFreeMode(world, stage);
            }

            if (playCount == 0) {
                continue;
            }

            // Ensure that it's a valid course, especially because a bug in a previous version
            // caused invalid courses to saved
            if (!isAllowedCourseNo(world, stage)) {
                // Clear it in the save data
                if (dInfo_c::isGameFlag(dInfo_c::GameFlag_e::COIN_BATTLE)) {
                    saveHeader.setPlayCountCoinBattle(world, stage, 0);
                } else {
                    saveHeader.setPlayCountFreeMode(world, stage, 0);
                }
                continue;
            }

            dMultiCourseSelect_c::setFavoriteCourse(world, stage, playCount);
        }
    }

    bool      isCoin = dInfo_c::isGameFlag(dInfo_c::GameFlag_e::COIN_BATTLE);
    StageNo_s stage =
        (!isCoin ? info->mFreeCourse : info->mCoinCourse)[mCurrPage][mCurrButton].mStage;
    dInfo_c::MultiCourse_s(&infoFavorites)[10] =
        !isCoin ? info->mFreeFavorite : info->mCoinFavorite;

    std::array backupFavorites = std::to_array(infoFavorites);
    for (auto& favorite : infoFavorites) {
        favorite = {{WORLD_e::COUNT, STAGE_e::COUNT}, dInfo_c::MultiClearState_e::NONE};
    }

    // If returning from a favorited course, select the one we played
    if (mCurrPage == 10) {
        for (auto& favorite : mFavorites) {
            if (favorite.mWorldNo == +stage.world && favorite.mStageNo == +stage.stage) {
                mCurrButton = std::distance(std::begin(mFavorites), &favorite);
            }
        }
    }

    for (auto& favorite : mFavorites) {
        favorite.mClearState = 0;
        for (auto& backupFav : backupFavorites) {
            if (favorite.mWorldNo == +backupFav.mStage.world &&
                favorite.mStageNo == +backupFav.mStage.stage) {
                favorite.mClearState = std::to_underlying(backupFav.mClearState);
            }
        }
    }

    for (std::size_t i = 0; i < std::size(infoFavorites); i++) {
        infoFavorites[i] = {
            mFavorites[i].getStageNo(),
            static_cast<dInfo_c::MultiClearState_e>(mFavorites[i].mClearState)
        };
    }

    setContentCourseNo(0, 0x14);
}

[[nsmbw(0x8079A7A0)]]
void dMultiCourseSelect_c::finalizeState_DispWait() {
    dInfo_c* info = dInfo_c::m_instance;

    for (int playerType = 0; playerType < CHARACTER_COUNT; playerType++) {
        int winCount = 0;

        if (playerType < 4) {
            winCount = info->mCoinBattleWin[playerType];
        } else {
            winCount = info->mExCoinBattleWin[playerType - 4];
        }

        dGameCom::LayoutDispNumberDigit(winCount, mpTRankStar[playerType], false);
    }

    setContentCourseNo(0, 0x14);
}

[[nsmbw_data(0x8093517C)]]
STAGE_e dMultiCourseSelect_c::scCourseOrder[9][10]{};

[[nsmbw(0x80799E80)]]
void dMultiCourseSelect_c::setContentCourseNo(int index, int count);

bool dMultiCourseSelect_c::isAllowedCourseNo(
    WORLD_e worldNo, STAGE_e courseNo
) {
    STAGE_e(&order)[10] = scCourseOrder[+worldNo];
    return std::find(std::begin(order), std::end(order), courseNo) != std::end(order);
}

[[nsmbw(0x8079C3F0)]]
void dMultiCourseSelect_c::getCourseOrderNo(WORLD_e worldNo, STAGE_e courseNo, int index) const;

[[nsmbw(0x8079C410)]]
void dMultiCourseSelect_c::getContentCourseNo(WORLD_e* worldNo, STAGE_e* courseNo, int index);

[[nsmbw(0x80799DF0)]]
void dMultiCourseSelect_c::setFavoriteCourse(WORLD_e worldNo, STAGE_e courseNo, int playCount);

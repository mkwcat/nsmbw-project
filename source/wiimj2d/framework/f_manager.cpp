// f_manager.cpp
// NSMBW .text: 0x80162E30 - 0x80163140

#include "f_manager.h"

#include "f_base.h"

[[nsmbw_data(0x80377D10)]]
fTrMgBaFu_c fManager_c::m_connectManage{nullptr};

[[nsmbw_data(0x80377D20)]]
fLiMgBaFuPr_c fManager_c::m_createManage{nullptr};

[[nsmbw_data(0x80377D34)]]
fLiMgBaFuPr_c fManager_c::m_executeManage{nullptr};

[[nsmbw_data(0x80377D48)]]
fLiMgBaFuPr_c fManager_c::m_drawManage{nullptr};

[[nsmbw_data(0x80377D5C)]]
fLiMgBaFuPr_c fManager_c::m_deleteManage{nullptr};

[[nsmbw_data(0x80377D70)]]
fLiMgBa_c fManager_c::m_searchManage[8];

[[nsmbw(0x80162E30)]]
int fManager_c::getSearchTableNum();

[[nsmbw(0x80162E40)]]
fBase_c* fManager_c::searchBaseByID(fBaseID_e id);

[[nsmbw(0x80162E90)]]
fBase_c* fManager_c::searchBaseByProfName(fProfName profName, const fBase_c* from);

[[nsmbw(0x80162EF0)]]
fBase_c* fManager_c::searchBaseByGroupType(u8 type, const fBase_c* from);

fBase_c* fManager_c::getNextBase(
    const fBase_c* from
) {
    if (from == nullptr) {
        return static_cast<fTrNdBa_c*>(m_connectManage.getRootNode())->getOwner();
    }

    if (fTrNdBa_c* next = from->m_manage.mConnectNode.getTreeNext(); next) {
        return next->getOwner();
    }
    return nullptr;
}

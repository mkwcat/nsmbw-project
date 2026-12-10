#pragma once

#include <egg/core/eggExpHeap.h>

namespace mHeap {

/* 0x8016E630 */
EGG::Heap* setCurrentHeap(EGG::Heap* i_heap);

extern EGG::ExpHeap* g_gameHeaps[3];
extern EGG::ExpHeap* g_archiveHeap;
extern EGG::ExpHeap* g_commandHeap;
extern EGG::ExpHeap* g_dylinkHeap;

class AutoCurrentHeapSimple_c {
public:
    AutoCurrentHeapSimple_c(
        EGG::Heap* i_NewHeap
    )
        : m_OldHeap(setCurrentHeap(i_NewHeap)) {}

    AutoCurrentHeapSimple_c(
        int i_NewHeapID
    )
        : AutoCurrentHeapSimple_c(g_gameHeaps[i_NewHeapID]) {}

    ~AutoCurrentHeapSimple_c() { setCurrentHeap(m_OldHeap); }

private:
    EGG::Heap* const m_OldHeap;
};

using AutoCurrentHeap_c = AutoCurrentHeapSimple_c;

} // namespace mHeap

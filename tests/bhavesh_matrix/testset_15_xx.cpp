#include <bhavesh_matrix.h>

using MatData = bhavesh::BHAVESH_DETAIL(matrix)::_tMatrixData<std::allocator<int>>;

bool test_15() {
    auto md  = MatData{ 10, 10, 5, {} };
    auto md2 = md;

    if (md._m_zM != md2._m_zM) return false;
    if (md._m_zN != md2._m_zN) return false;
    if (std::abs(md._m_pBegin - md2._m_pBegin) < 100) return false;

    for (int i = 0; i != 100; ++i) {
        if (md._m_pBegin[i] != 5 || md2._m_pBegin[i] != 5) return false;
    }
    
    return true;
}

bool test_16() {
    auto md  = MatData{ 10, 10, 5, {} };
    auto* ptr1 = md._m_pBegin;
    auto md2 = std::move(md);

    if (md._m_zM != md2._m_zM) return false;
    if (md._m_zN != md2._m_zN) return false;

    if (md2._m_pBegin != ptr1) return false;
    if (md._m_pBegin != nullptr) return false;

    for (int i = 0; i != 100; ++i) {
        if (md2._m_pBegin[i] != 5) return false;
    }

    return true;
}


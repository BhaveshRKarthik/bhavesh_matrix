#pragma warning(disable: 4464)
#include "../test.h"
#include <bhavesh_matrix.h>
#include <list>
#include <numeric>

using namespace std;

using MatData = bhavesh::BHAVESH_DETAIL(matrix)::_tMatrixData<std::allocator<int>>;

static_assert(!bhavesh::BHAVESH_DETAIL(matrix)::_tSizedSentinelFor<list<int>::iterator, list<int>::iterator>::value, "");
static_assert(bhavesh::BHAVESH_DETAIL(matrix)::_tSentinelFor<list<int>::iterator, list<int>::iterator>::value, "");

bool test_8() {
    list<int> v(100);
    std::iota(v.begin(), v.end(), 0);
    auto mat_data = MatData(10, 10, begin(v), end(v), bhavesh::silence_none, std::allocator<int>{});
    for (int i = 0; i != 100; ++i) {
        if (mat_data._m_pBegin[i] != i) return false;
    }
    return true;
}

bool test_9() {
    list<int> v(100);
    std::iota(v.begin(), v.end(), 0);
    try {
        auto mat_data = MatData(5, 10, begin(v), end(v), bhavesh::silence_none, std::allocator<int>{});
    } catch ([[msvc::maybe_unused]] bhavesh::invalid_size& e) {
        return true;
    }
    return false;
}

bool test_10() {
    list<int> v(100);
    std::iota(v.begin(), v.end(), 0);
    auto mat_data0 = MatData(5, 10, begin(v), end(v), bhavesh::silence_more, std::allocator<int>{});
    auto mat_data1 = MatData(5, 10, begin(v), end(v), bhavesh::silence_both, std::allocator<int>{});
    for (int i = 0; i != 50; ++i) {
        if (mat_data0._m_pBegin[i] != i) return false;
        if (mat_data1._m_pBegin[i] != i) return false;
    }
    return true;
}

bool test_11() {
    list<int> v(100);
    std::iota(v.begin(), v.end(), 0);
    try {
        auto mat_data = MatData(22, 10, begin(v), end(v), bhavesh::silence_none, std::allocator<int>{});
    } catch ([[msvc::maybe_unused]] bhavesh::invalid_size& e) {
        return true;
    }
    return false;
}

bool test_12() {
    list<int> v(100);
    std::iota(v.begin(), v.end(), 0);
    auto mat_data0 = MatData(11, 10, begin(v), end(v), bhavesh::silence_less, std::allocator<int>{});
    auto mat_data1 = MatData(11, 10, begin(v), end(v), bhavesh::silence_both, std::allocator<int>{});
    for (int i = 0; i != 100; ++i) {
        if (mat_data0._m_pBegin[i] != i) return false;
        if (mat_data1._m_pBegin[i] != i) return false;
    }
    for (int i = 100; i != 110; ++i) {
        if (mat_data0._m_pBegin[i]) return false;
        if (mat_data1._m_pBegin[i]) return false;
    }
    return true;
}
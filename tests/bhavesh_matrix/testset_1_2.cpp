#pragma warning(disable: 4464)
#include "../test.h"
#include <bhavesh_matrix.h>
#include <numeric>
#include <vector>
using namespace std;

using MatData = bhavesh::BHAVESH_DETAIL(matrix)::_tMatrixData<std::allocator<int>>;

bool test_1() {
    auto mat_data = MatData{ 5, 5, std::allocator<int>{} };
    for (int i = 0; i != 25; ++i) {
        if (mat_data._m_pBegin[i] != 0) return false;
    }
    return true;
}

bool test_2() {
    auto mat_data = MatData{ 5, 5, 100, std::allocator<int>{} };
    for (int i = 0; i != 25; ++i) {
        if (mat_data._m_pBegin[i] != 100) return false;
    }
    return true;
}

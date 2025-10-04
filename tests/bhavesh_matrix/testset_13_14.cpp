#pragma warning(disable: 4464)
#include "../test.h"
#include <bhavesh_matrix.h>

struct lifetime_checker {
    static size_t num_alive;
    lifetime_checker() { num_alive++; }
    ~lifetime_checker() { num_alive--; }
};

struct killing_lifetime_checker : lifetime_checker {
    static size_t num_alive;
    killing_lifetime_checker() {
        if (num_alive > 10 && !(rand() % 16)) throw 0;
        num_alive++;
    }
    ~killing_lifetime_checker() { num_alive--; }
};

template <typename checker>
struct lock {
    size_t init_val;
    lock() : init_val(checker::num_alive) {}
    ~lock() noexcept(false) {
        if (checker::num_alive != init_val) throw std::exception("Lifetime Violation");
    }
};

size_t lifetime_checker::num_alive = 0;
size_t killing_lifetime_checker ::num_alive = 0;

bool test_13() {
    lock<lifetime_checker> lck;
    auto mat_data = bhavesh::BHAVESH_DETAIL(matrix)::_tMatrixData<std::allocator<lifetime_checker>>{ 10, 10, std::allocator<lifetime_checker>{} };
    return true;
}

bool test_14() {
    lock<lifetime_checker> lck1;
    lock<killing_lifetime_checker> lck2;
    try {
        auto mat_data = bhavesh::BHAVESH_DETAIL(matrix)::_tMatrixData<std::allocator<killing_lifetime_checker>>{ 10, 10, std::allocator<killing_lifetime_checker>{} };
    } catch (int) {
        return true;
    }
    return false;
}
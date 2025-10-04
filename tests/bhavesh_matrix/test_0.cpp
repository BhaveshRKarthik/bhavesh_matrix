#pragma warning(disable : 4464)
#include "../test.h"
#include <bhavesh_matrix.h>
#include <istream>
#include <list>
#include <vector>

bool test_0() {
    using namespace bhavesh::BHAVESH_DETAIL(matrix);

#ifndef BHAVESH_CXX20
    static_assert(_tBooleanTestable<void*>::value, "");
    static_assert(_tBooleanTestable<bool>::value, "");
    static_assert(_tBooleanTestable<int>::value, "");
#endif

    static_assert(!_tSentinelFor<int, int>::value, "");
    static_assert(!_tSentinelFor<int*, int>::value, "");
    static_assert(!_tSentinelFor<int*, std::nullptr_t>::value, "");
    static_assert(!_tSentinelFor<int*, const float*>::value, "");
    static_assert(_tSentinelFor<int*, const int*>::value, "");
    static_assert(_tSentinelFor<int*, const int* const&>::value, "");
    static_assert(_tSentinelFor<int*, const int*&>::value, "");
    static_assert(_tSentinelFor<int*, const int*&&>::value, "");
    static_assert(_tSentinelFor<std::list<int>::iterator, std::list<int>::const_iterator>::value, "");
    static_assert(_tSentinelFor<std::vector<int>::iterator, std::vector<int>::const_iterator>::value, "");
    static_assert(_tSentinelFor<std::istream_iterator<int, char>, std::istream_iterator<int, char>>::value, "");

    static_assert(!_tSizedSentinelFor<int, int>::value, "");
    static_assert(!_tSizedSentinelFor<int*, int>::value, "");
    static_assert(!_tSizedSentinelFor<int*, std::nullptr_t>::value, "");
    static_assert(!_tSizedSentinelFor<int*, const float*>::value, "");
    static_assert(_tSizedSentinelFor<int*, const int*>::value, "");
    static_assert(_tSizedSentinelFor<int*, const int* const&>::value, "");
    static_assert(_tSizedSentinelFor<int*, const int*&>::value, "");
    static_assert(_tSizedSentinelFor<int*, const int*&&>::value, "");
    static_assert(!_tSizedSentinelFor<std::list<int>::iterator, std::list<int>::const_iterator>::value, "");    // lists arent sized
    static_assert(_tSizedSentinelFor<std::vector<int>::iterator, std::vector<int>::const_iterator>::value, ""); // vectors are sized (contiguous)
    static_assert(!_tSizedSentinelFor<std::istream_iterator<int, char>, std::istream_iterator<int, char>>::value, "");

    static_assert(_tIsMatrixRange<std::allocator<int>, int*>::value, "");
    static_assert(_tIsMatrixRange<std::allocator<int>, std::vector<int>::iterator>::value, "");
    static_assert(_tIsMatrixRange<std::allocator<int>, std::list<int>::iterator>::value, "");

#ifdef BHAVESH_CXX20

    static_assert(_cIsMatrixRangeOfRange<std::allocator<int>, int(*)[5]>);
    static_assert(_cIsMatrixRangeOfRange<std::allocator<int>, std::vector<std::vector<int>>::iterator>);
    static_assert(!_cIsMatrixRangeOfRange<std::allocator<int>, std::vector<int>::iterator>);

#endif

    return true;
}

<h1>
	<small>bhavesh::detail::matrix::</small>_tSentinelFor, _tSizedSentinelFor</p>
</h1>

```cpp
template<typename Sentinel, typename Iter>
struct _tSentinelFor;

template<typename Sentinel, typename Iter>
struct _tSizedSentinelFor;
```

`_tSentinelFor` checks whether [Iter, Sentinel) can be thought of as a half-open range. 
That is, if `Iter` represents an iterator and if `Sentinel` acts as a sentinel for `Iter`<br>
`_tSizedSentinelFor` checks whether size of range can be decided cheaply (by using `operator-`)

Both derive from `std::integral_constant<bool, B>` where B indicates whether they satisfy the condition or not.

Both use `std::sentinel_for` and `std::sized_sentinel_for` for their boolean conditions from C++20 onwards.

<style>
.markdown-body {
    font-size: 12px;
}
pre {
    display: inline-block;
    max-width: 100%;
    margin: 0;
    padding: 0.25em 0.5em;
}
</style>
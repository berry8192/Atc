#!/usr/bin/env python3
"""上位のコードを手元の g++ 9.4 で通すための、意味を変えない置き換え（GCC 15 / C++23 にしかないものを古い書き方に）。

元のファイルは触らず、others/top10/patched/ に写しを作る。
  python3 -I tools/topcode/patch_compat.py others/top10
"""
import os
import re
import sys

d = sys.argv[1]
out = os.path.join(d, "patched")
os.makedirs(out, exist_ok=True)


def shuf(m):
    # __builtin_shufflevector(a, b, i, j, ...) → __builtin_shuffle(a, b, (Mask){i, j, ...})  添字の意味は同じ（N 以上は b から）
    a, b, idx, mask = m.group(1), m.group(2), m.group(3), m.group(4)
    return "__builtin_shuffle(%s, %s, (%s){%s})" % (a, b, mask, idx)


for f in sorted(os.listdir(d)):
    if not f.endswith(".cc"):
        continue
    s = open(os.path.join(d, f), encoding="utf-8").read()
    n0 = s
    if f.startswith("01_"):
        # Lanes は int x8、Quad は uint32 x4。添字は定数
        s = s.replace("__builtin_shufflevector(v, v, 4, 5, 6, 7, 0, 1, 2, 3)", "__builtin_shuffle(v, v, (Lanes){4, 5, 6, 7, 0, 1, 2, 3})")
        s = s.replace("__builtin_shufflevector(v, v, 2, 3, 0, 1, 6, 7, 4, 5)", "__builtin_shuffle(v, v, (Lanes){2, 3, 0, 1, 6, 7, 4, 5})")
        s = s.replace("__builtin_shufflevector(ahead, ahead, 3, 3, 3, 3)", "__builtin_shuffle(ahead, ahead, (Quad){3, 3, 3, 3})")
        s = s.replace("__builtin_shufflevector(folded, Quad{}, 4, 0, 1, 2)", "__builtin_shuffle(folded, Quad{}, (Quad){4, 0, 1, 2})")
        s = s.replace("__builtin_shufflevector(last ^ (last >> 19), last, 0, 5, 2, 7)", "__builtin_shuffle(last ^ (last >> 19), last, (Quad){0, 5, 2, 7})")
        s = s.replace("__builtin_shufflevector(chain, Quad{}, 4, 5, 0, 1)", "__builtin_shuffle(chain, Quad{}, (Quad){4, 5, 0, 1})")
    if f.startswith("02_"):
        shim = ("\n// --- 手元の g++ 9 用の置き換え（patch_compat.py）---\n"
                "#define _mm256_cvtsi256_si32(x) _mm_cvtsi128_si32(_mm256_castsi256_si128(x))\n"
                "template <class To, class From> inline To bit_cast(const From& f) { To t; std::memcpy(&t, &f, sizeof t); return t; }\n")
        s = s.replace("#include <x86intrin.h>\n", "#include <x86intrin.h>\n" + shim, 1)
    if f.startswith("07_"):
        # g++ 9 には <span> がない。使っているのは std::span<const T>（size / [] / begin / end / first / subspan / data）だけ
        shim = """// --- 手元の g++ 9 用の置き換え（patch_compat.py）: 最小限の std::span ---
#include <cstddef>
#include <iterator>
#include <type_traits>
namespace std {
inline constexpr size_t dynamic_extent = size_t(-1);
template <class T, size_t E = dynamic_extent> class span {
  T* p_ = nullptr; size_t n_ = 0;
 public:
  using element_type = T; using value_type = remove_cv_t<T>; using size_type = size_t; using difference_type = ptrdiff_t;
  using pointer = T*; using reference = T&; using iterator = T*; using const_iterator = T*;
  constexpr span() noexcept = default;
  constexpr span(T* p, size_t n) noexcept : p_(p), n_(n) {}
  constexpr span(T* b, T* e) noexcept : p_(b), n_(size_t(e - b)) {}
  template <size_t N> constexpr span(T (&a)[N]) noexcept : p_(a), n_(N) {}
  template <class C, class P = decltype(std::data(std::declval<C&>())), enable_if_t<is_convertible_v<P, T*>, int> = 0>
  constexpr span(C& c) noexcept : p_(std::data(c)), n_(std::size(c)) {}
  template <class C, class P = decltype(std::data(std::declval<const C&>())), enable_if_t<is_convertible_v<P, T*>, int> = 0>
  constexpr span(const C& c) noexcept : p_(std::data(c)), n_(std::size(c)) {}
  template <class U, size_t E2, enable_if_t<is_convertible_v<U*, T*>, int> = 0>
  constexpr span(const span<U, E2>& o) noexcept : p_(o.data()), n_(o.size()) {}
  constexpr T* data() const noexcept { return p_; }
  constexpr size_t size() const noexcept { return n_; }
  constexpr bool empty() const noexcept { return n_ == 0; }
  constexpr T& operator[](size_t i) const { return p_[i]; }
  constexpr T& front() const { return p_[0]; }
  constexpr T& back() const { return p_[n_ - 1]; }
  constexpr T* begin() const noexcept { return p_; }
  constexpr T* end() const noexcept { return p_ + n_; }
  constexpr span<T> first(size_t k) const { return {p_, k}; }
  constexpr span<T> last(size_t k) const { return {p_ + n_ - k, k}; }
  constexpr span<T> subspan(size_t off, size_t k = dynamic_extent) const { return {p_ + off, k == dynamic_extent ? n_ - off : k}; }
};
}
"""
        s = s.replace("#include <span>\n", shim, 1)
    if f.startswith("03_") or f.startswith("09_"):
        shim = ("\n// --- 手元の g++ 9 用の置き換え（patch_compat.py）---\n"
                "namespace std { inline int bit_width(unsigned long long x) { return x ? 64 - __builtin_clzll(x) : 0; } }\n")
        s = s.replace("#include <bit>\n", "#include <bit>\n" + shim, 1)
    left = s.count("__builtin_shufflevector")
    open(os.path.join(out, f), "w", encoding="utf-8").write(s)
    print("%-30s %s%s" % (f, "書き換えあり" if s != n0 else "そのまま", "（shufflevector 残り %d）" % left if left else ""))

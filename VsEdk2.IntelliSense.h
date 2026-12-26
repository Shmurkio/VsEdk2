#pragma once

#if defined(__INTELLISENSE__) && defined(_M_X64)
typedef char* __builtin_ms_va_list;
#endif

#if defined(__INTELLISENSE__) && defined(__cplusplus)
#include <utility>

namespace VsEdk2::IntelliSense
{
    template <class T>
    concept NoTupleSize = !requires
    {
        std::tuple_size<T>::value;
    };
}

template <VsEdk2::IntelliSense::NoTupleSize T>
struct std::tuple_size<const T>;
#endif

#pragma once

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <new>
#include <iostream>

namespace hw16 {

    template <typename T>
    class allocator
    {
    public:
        using value_type = T;
        using size_type       = std::size_t;
        using difference_type = std::ptrdiff_t;

        allocator() noexcept {}

        template <typename U>
        allocator(const allocator<U>&) noexcept {}

        T* allocate(std::size_t n)
        {
            if (n == 0)
                return nullptr;

            if (n > max_size())
                throw std::bad_alloc{};

            void* ptr = ::operator new(n * sizeof(T));

            std::cout << "[allocator] allocate   "
                      << n << " x " << sizeof(T)
                      << " bytes  ->  @" << ptr << '\n';

            return static_cast<T*>(ptr);
        }

        void deallocate(T* p, std::size_t n) noexcept
        {
            std::cout << "[allocator] deallocate "
                      << n << " x " << sizeof(T)
                      << " bytes  <-  @" << static_cast<void*>(p) << '\n';

            ::operator delete(static_cast<void*>(p));
        }

        template <typename U>
        bool operator==(const allocator<U>&) const noexcept
        {
            return true;
        }

        template <typename U>
        bool operator!=(const allocator<U>& other) const noexcept
        {
            return !(*this == other);
        }

    private:
        static constexpr std::size_t max_size() noexcept
        {
            return std::numeric_limits<std::size_t>::max() / sizeof(T);
        }
    };

}
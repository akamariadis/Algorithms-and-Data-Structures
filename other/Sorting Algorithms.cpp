// Optimized code

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <utility>
#include <vector>

void bubble_sort(int a[], std::size_t n) {
    if (!a || n < 2) return;

    std::size_t bound = n - 1;
    while (bound > 0) {
        std::size_t last_swap = 0;
        for (std::size_t j = 0; j < bound; ++j) {
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                last_swap = j;
            }
        }
        bound = last_swap;
    }
}

void selection_sort(int a[], std::size_t n) {
    if (!a || n < 2) return;

    for (std::size_t i = 0; i < n - 1; ++i) {
        std::size_t min_pos = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (a[j] < a[min_pos]) {
                min_pos = j;
            }
        }
        if (min_pos != i) {
            std::swap(a[i], a[min_pos]);
        }
    }
}

void insertion_sort(int a[], std::size_t n) {
    if (!a || n < 2) return;

    for (std::size_t i = 1; i < n; ++i) {
        const int key = a[i];
        std::size_t j = i;
        while (j > 0 && a[j - 1] > key) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = key;
    }
}

namespace {

void merge_sort_impl(int a[], int buf[], std::size_t first, std::size_t last) {
    if (first >= last) return;
    const std::size_t mid = first + (last - first) / 2;
    merge_sort_impl(a, buf, first, mid);
    merge_sort_impl(a, buf, mid + 1, last);
    if (a[mid] <= a[mid + 1]) return;
    const std::size_t left_len = mid - first + 1;
    std::copy(a + first, a + mid + 1, buf);
    std::size_t i = 0;
    std::size_t j = mid + 1;
    std::size_t k = first;
    while (i < left_len && j <= last) {
        if (buf[i] <= a[j]) a[k++] = buf[i++];
        else                a[k++] = a[j++];
    }
    while (i < left_len) {
        a[k++] = buf[i++];
    }
}

void quick_sort_impl(int a[], std::size_t first, std::size_t last) {
    while (first < last) {
        if (last - first == 1) {
            if (a[first] > a[last]) std::swap(a[first], a[last]);
            return;
        }
        const std::size_t mid = first + (last - first) / 2;
        if (a[mid] < a[first])  std::swap(a[first], a[mid]);
        if (a[last] < a[first]) std::swap(a[first], a[last]);
        if (a[last] < a[mid])   std::swap(a[mid], a[last]);
        const int pivot = a[mid];
        std::size_t i = first;
        std::size_t j = last;
        while (true) {
            do { ++i; } while (a[i] < pivot);
            do { --j; } while (a[j] > pivot);
            if (i >= j) break;
            std::swap(a[i], a[j]);
        }
        if (j - first < last - (j + 1)) {
            if (first < j) quick_sort_impl(a, first, j);
            first = j + 1;
        } else {
            if (j + 1 < last) quick_sort_impl(a, j + 1, last);
            last = j;
        }
    }
}

void print_array(const int a[], std::size_t n) {
    for (std::size_t i = 0; i < n; ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << a[i];
    }
    std::cout << '\n';
}

}

void merge_sort(int a[], std::size_t n) {
    if (!a || n < 2) return;
    std::vector<int> buf((n + 1) / 2);
    merge_sort_impl(a, buf.data(), 0, n - 1);
}

void quick_sort(int a[], std::size_t n) {
    if (!a || n < 2) return;
    quick_sort_impl(a, 0, n - 1);
}

int main() {
    int a1[] = {1, 5, 4, 7, 2, 8, 10, 3, 9, 6};
    int a2[] = {3, 6, 1, 8, 10, 9, 7, 4, 2, 5};
    int a3[] = {1, 3, 5, 2, 4, 7, 6, 8, 9, 10};
    int a4[] = {10, 9, 8, 6, 7, 4, 3, 2, 5, 1};
    int a5[] = {1, 4, 7, 8, 9, 10, 2, 3, 5, 6};
    bubble_sort(a1, std::size(a1));
    selection_sort(a2, std::size(a2));
    insertion_sort(a3, std::size(a3));
    merge_sort(a4, std::size(a4));
    quick_sort(a5, std::size(a5));
    print_array(a1, std::size(a1));
    print_array(a2, std::size(a2));
    print_array(a3, std::size(a3));
    print_array(a4, std::size(a4));
    print_array(a5, std::size(a5));
    return 0;
}

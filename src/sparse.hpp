//
// Created by mkowa on 26.05.2025.
//

#pragma once

#include <complex>
#include <array>
#include <cstdint>
#include <vector>
#include <iostream>
#include <optional>
#include <algorithm>
#include <ranges>

constexpr unsigned SPARSE_SET_MAX_ENT = std::numeric_limits<uint16_t>::max() - 1;

template<typename T>
class sparse_vector {
    using sparse_type = typename std::uint16_t;
    using dense_type = std::pair<T, sparse_type>;
    std::vector<dense_type> dense;
    std::array<sparse_type, SPARSE_SET_MAX_ENT> sparse = {0};
    sparse_type max_id;

public:

    struct iterator {
        using iterator_category = std::random_access_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = value_type *;  // or also T*
        using reference = value_type &;  // or also T&

        using internal_iter = typename std::vector<dense_type>::iterator;
        internal_iter it;

        iterator(internal_iter _it) : it(_it) {}

        reference operator*() const { return it->first; }

        pointer operator->() const { return &it->first; }

        iterator &operator++() {
            ++it;
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }


        iterator &operator--() {
            --it;
            return *this;
        }

        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }

        iterator &operator+=(difference_type n) {
            it += n;
            return *this;
        }

        iterator &operator-=(difference_type n) {
            it -= n;
            return *this;
        }

        iterator operator+(difference_type n) const { return iterator(it + n); }

        iterator operator-(difference_type n) const { return iterator(it - n); }

        difference_type operator-(const iterator &other) const { return it - other.it; }

        reference operator[](difference_type n) const { return it[n].first; }

        bool operator==(const iterator &other) const { return it == other.it; }

        bool operator!=(const iterator &other) const { return it != other.it; }

        auto operator<=>(const iterator &other) const = default;


        // ... implement rest
    };

    sparse_type currentSize;;

    sparse_vector() {
        max_id = SPARSE_SET_MAX_ENT - 1;
        currentSize = 0;
    }

    void push_back(const sparse_type &where, T &&what) {

        if (where > max_id) {
            throw std::runtime_error("Attempting to push_back element with id: " + std::to_string(where) + " but " +
                                     std::to_string(max_id) + " is the max id supported by the set!\n");
        }
        if (contains(where))
            throw std::runtime_error("Attempting to push_back element with id: " + std::to_string(where) +
                                     " but it's already in the vector!");
        dense.push_back(std::make_pair(what, where));
        sparse[where] = currentSize + 1;
        currentSize++;
    }

    bool contains(sparse_type id) {
        if (id > max_id) return false;
        return (sparse[id] != 0);
    }

    std::optional<T> ifContainsGet(sparse_type id) {
        if (id > max_id) return {};
        if (sparse[id] == 0) return {};
        return {dense[sparse[id] - 1].first};

    }

    void remove(size_t id) {
        if (!contains(id)) return;
        // remove(2)
        //S: 4  1  3  2
        //D: d1 d3 d2 d0
        auto lastdata_id = dense[currentSize - 1].second; //0
        std::swap(dense[sparse[id] - 1], dense[sparse[lastdata_id] - 1]);
        // remove(2) // swap (dense[2],dense[3])
        //S: 3  0  2  1
        //D: d1 d3 d0 d2
        std::swap(sparse[id], sparse[lastdata_id]);
        //S: 2  0  3  1 // swap (sparse(2), sparse(0))
        //D: d1 d3 d0 d2
        //delete sparse[id];
        sparse[id] = 0;
        //S: 2  0  -  1 // swap (sparse(2), sparse(0))
        //D: d1 d3 d0 d2
        dense.pop_back();
        currentSize--;
    }

    void ifContainsRemove(sparse_type id) {
        if (id > max_id) return;
        if (sparse[id] == 0) return;
        remove(id);

    }

    void shrink_to_fit() {
        dense.shrink_to_fit();
    }

    void reserve(int n) {
        dense.reserve(n);
    }

    void clear() {
        while (!empty()) {
            remove(dense.back().second);
        }
    }

    bool empty() {
        return (currentSize == 0);
    }

    iterator begin() { return iterator(dense.begin()); }

    iterator end() { return iterator(dense.begin() + currentSize); }

    size_t size() {
        return currentSize;
    }

    T &get(sparse_type i) {
        if (!contains(i))
            throw std::runtime_error(
                    "Attempting to get value with id " + std::to_string(i) + " that is not in sparse vector!");;
        return dense[sparse[i] - 1].first;
    }

    void swap(sparse_type one, sparse_type other) {
        auto one_pos = sparse[one] - 1;
        auto other_pos = sparse[other] - 1;

        std::swap(sparse[one], sparse[other]);
        std::swap(dense[one_pos], dense[other_pos]);
    }

    void sortFirst(std::function<bool(T, T)> pred) {

        for (int i = 1; i < currentSize; i++) {
            if (pred(dense[i - 1].first, dense[i].first)) {
                swap(dense[i - 1].second, dense[i].second);
            } else break;
        }
    }

    void sortIntoPlace(sparse_type &id, std::function<bool(const T &, const T &)> pred) {

    }

    void insertSorted(const sparse_type &where, T &&what, std::function<bool(const T &, const T &)> pred) {
        push_back(where, std::forward<T>(what)); // what is at sparse[where]-1
        for (int i = currentSize - 2; i >= 0; i--) {
            if (!pred(what, dense[i].first)) swap(where, dense[i].second);
            else break;
        }
    }

    T &operator[](sparse_type i) {
        return get(i);
    }

    /*  void sort(std::function<bool(const T&, const T&)> pred) {
          int lim = currentSize;
          bool done = false;

          while (!done) {
              done = true;
              for (int i = 1; i < lim; i++) {
                  if (pred(dense[i - 1].first, dense[i].first)) {
                      swap(dense[i - 1].second, dense[i].second);
                      done = false;
                  }
              }
              lim -= 1;
          }
      }*/
    template<typename... Args>
    void emplace_back(const sparse_type &where, Args &&... args) {
        if (where > max_id) {
            throw std::runtime_error("Attempting to emplace_back element with id: " + std::to_string(where) + " but " +
                                     std::to_string(max_id) + " is the max id supported by the set!\n");
        }

        if (contains(where)) {
            throw std::runtime_error("Attempting to emplace_back element with id: " + std::to_string(where) +
                                     " but it's already in the vector!");
        }

        // Constructs value_type in-place using Args... args
        dense.emplace_back(std::piecewise_construct, std::forward_as_tuple(std::forward<Args>(args)...),
                           std::forward_as_tuple(where));
        sparse[where] = currentSize + 1;
        currentSize++;
    }

    void sort(std::function<bool(const T &, const T &)> pred) {

        //std::ranges::sort(begin(), end(), pred);
        std::sort(dense.begin(), dense.end(), [&](const auto &a, const auto &b) {
            return pred(a.first, b.first);
        });
        // Update sparse
        for (sparse_type i = 0; i < currentSize; ++i) {
            sparse[dense[i].second] = i + 1;
        }
    }
};


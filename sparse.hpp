//
// Created by mkowa on 26.05.2025.
//

#pragma once

#include <complex>
#include <array>
#include <cstdint>
#include <vector>
#include <iostream>

//TODO: MAKE EXTERN?
constexpr unsigned SPARSE_SET_MAX_ENT = std::numeric_limits<uint16_t>::max() - 1;

//template<class T>
//concept identifiable = requires(T &k) { k.id; };

template<typename value_type>
class sparse_vector {
    using sparse_type = typename std::uint16_t;
    using dense_type = std::pair<value_type, sparse_type>;
    std::vector<dense_type> dense;
    std::array<sparse_type, SPARSE_SET_MAX_ENT> sparse = {0};
    sparse_type max_id;

public:
    sparse_type currentSize;;

    sparse_vector() {
        max_id = SPARSE_SET_MAX_ENT - 1;
        currentSize = 0;
    }

    void push_back(const sparse_type &where,  value_type &&what) {

        if (where > max_id) {
            throw std::runtime_error(
                    "Attempting to push_back element with id: " + std::to_string(where) + " but " + std::to_string(
                            max_id) +
                    " is the max id supported by the set!\n");
        }
        if (contains(where))
            throw std::runtime_error(
                    "Attempting to push_back element with id: " + std::to_string(where) +
                    " but it's already in the vector!");
        dense.push_back(std::make_pair(what, where));
        sparse[where] = currentSize + 1;
        currentSize++;
    }

    bool contains(sparse_type id) {
        if (id > max_id) return false;
        return (sparse[id] != 0);
    }

    value_type *ifContainsGet(sparse_type id) {
        if (id > max_id) return nullptr;
        if (sparse[id] == 0) return nullptr;
        return &dense[sparse[id-1]].first;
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

    void shrink_to_fit() {
        dense.shrink_to_fit();
    }

    void reserve(int n) {
        dense.reserve(n);
    }

    void clear() {
        for (auto &x: this) {
            remove(x.id);
        }
    }

    bool empty() {
        return (currentSize == 0);
    }

    auto begin() {
        return dense.begin();
    }

    auto end() {
        return dense.begin() + currentSize;
    }

    size_t size() {
        return currentSize;
    }

    value_type &get(sparse_type i) {
        if (!contains(i))
            throw std::runtime_error(
                    "Attempting to get value with id " + std::to_string(i) + " that is not in sparse vector!");;
        return dense[sparse[i] - 1].first;
    }
};


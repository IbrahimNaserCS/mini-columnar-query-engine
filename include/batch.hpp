#pragma once

#include "storage.hpp"

#include <span>
#include <vector>
#include <cstdint>
#include <cstddef>
#include <algorithm>

struct Batch
{
    std::span<const int32_t> ages;
    std::span<const double> salaries;
    std::vector<std::size_t> indices;
};

void column_store_batch(Batch& batch, const ColumnStore& col_store, std::size_t starting_offset, std::size_t batch_size);

void populate_indices(Batch& batch);

void vectorized_aggregate(const Batch& batch, double& salary_sum, std::size_t& count);
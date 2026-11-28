#include "batch.hpp"

#include <ranges>

void column_store_batch(Batch& batch, const ColumnStore& col_store, std::size_t starting_offset, std::size_t batch_size)
{
    auto ages = col_store.get_ages_span();
    auto salaries = col_store.get_salaries_span();
    if (starting_offset > ages.size())
    {
        throw std::out_of_range("starting_offset larger than size of spans");
    }
    batch.indices.clear();
    batch.ages = ages.subspan(starting_offset, std::min(batch_size, ages.size() - starting_offset));
    batch.salaries = salaries.subspan(starting_offset, std::min(batch_size, salaries.size() - starting_offset));
}

void populate_indices(Batch& batch)
{
    for (std::size_t i{}; i != batch.ages.size(); ++i)
    {
        if (batch.ages[i] > 30) batch.indices.push_back(i);
    }
}

void vectorized_aggregate(const Batch& batch, double& salary_sum, std::size_t& count)
{
    for (const auto index : batch.indices)
    {
        salary_sum += batch.salaries[index];
        count++;
    }
}
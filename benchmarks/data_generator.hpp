#pragma once

#include "storage.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>

struct EmployeeDataset
{
    RowStore rows;
    ColumnStore columns;
};

enum class MatchOrder
{
    Mixed,
    Grouped
};

// Selectivity is a whole percentage. Fractional match counts round down.
// Grouped order places all employees aged over 30 first.
inline EmployeeDataset generate_employee_dataset(
    std::size_t row_count, int selectivity_percent, MatchOrder match_order = MatchOrder::Mixed)
{
    if (selectivity_percent < 0 || selectivity_percent > 100)
    {
        throw std::invalid_argument("Selectivity must be between 0 and 100 percent");
    }
    if (row_count > std::numeric_limits<std::int32_t>::max())
    {
        throw std::invalid_argument("Row count exceeds the range of employee IDs");
    }

    std::size_t matches_remaining =
        static_cast<std::uint64_t>(row_count) * static_cast<unsigned>(selectivity_percent) / 100;
    std::mt19937 random{42};
    std::uniform_int_distribution<std::int32_t> younger_age{18, 30};
    std::uniform_int_distribution<std::int32_t> older_age{31, 65};
    std::uniform_int_distribution<int> salary{35'000, 180'000};

    EmployeeDataset dataset;
    for (std::size_t i = 0; i < row_count; ++i)
    {
        // In mixed order, sample from the remaining rows to keep the count exact.
        std::uniform_int_distribution<std::size_t> select_match{0, row_count - i - 1};
        const bool matches = match_order == MatchOrder::Grouped
            ? matches_remaining > 0
            : select_match(random) < matches_remaining;
        matches_remaining -= matches;

        const Employee employee{
            static_cast<std::int32_t>(i + 1),
            matches ? older_age(random) : younger_age(random),
            static_cast<double>(salary(random))
        };
        dataset.rows.insert(employee);
        dataset.columns.insert(employee);
    }

    return dataset;
}

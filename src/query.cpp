#include "query.hpp"

#include <stdexcept>

std::optional<double> average_salary_row(const RowStore& row_store)
{
    double total_salaries{};
    std::size_t over_30{};
    for (std::size_t i{}; i != row_store.size(); ++i)
    {
        auto employee = row_store.get(i);
        if (employee.age > 30)
        {
            total_salaries += employee.salary;
            over_30++;
        }
    }
    if (over_30) return total_salaries / over_30;
    return std::nullopt;
}
/*
std::optional<double> average_salary_col(const ColumnStore& col_store)
{
    double total_salaries{};
    std::size_t over_30{};
    for (std::size_t i{}; i != col_store.size(); ++i)
    {
        if (col_store.get_age(i) > 30)
        {
            total_salaries += col_store.get_salary(i);
            over_30++;
        }
    }
    if (over_30) return total_salaries / over_30;
    return std::nullopt;
}
*/
std::optional<double> average_salary_col(const ColumnStore& col_store)
{
    auto ages_span = col_store.get_ages_span();
    auto salaries_span = col_store.get_salaries_span();
    double total_salaries{};
    std::size_t over_30{};
    for (std::size_t i{}; i != col_store.size(); ++i)
    {
        if (ages_span[i] > 30)
        {
            total_salaries += salaries_span[i];
            over_30++;
        }
    }
    if (over_30) return total_salaries / over_30;
    return std::nullopt;
}

std::optional<double> average_salary_col_branchless(const ColumnStore& col_store)
{
    auto ages_span = col_store.get_ages_span();
    auto salaries_span = col_store.get_salaries_span();
    double total_salaries{};
    std::size_t over_30{};
    for (std::size_t i{}; i != col_store.size(); ++i)
    {
        double to_add = ages_span[i] > 30 ? salaries_span[i] : 0;
        over_30 += (ages_span[i] > 30);
        total_salaries += to_add;
    }
    if (over_30) return total_salaries / over_30;
    return std::nullopt;
}

std::optional<double> execute_pipeline(const ColumnStore& col_store, const std::size_t batch_size)
{
    if (batch_size == 0) throw std::invalid_argument("Batch size must be > 0");
    Batch batch{};
    double salary_sum{};
    std::size_t count{};
    std::size_t i{};
    while (i < col_store.size())
    {
        column_store_batch(batch, col_store, i, batch_size);
        i += batch.ages.size();
        populate_indices(batch);
        vectorized_aggregate(batch, salary_sum, count);
    }
    if (count == 0) return std::nullopt;
    return salary_sum / count;
}
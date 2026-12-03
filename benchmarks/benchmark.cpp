#include "data_generator.hpp"
#include "query.hpp"

#include <chrono>
#include <optional>
#include <iostream>
#include <utility>
#include <algorithm>

template <typename T>
std::pair<std::vector<double>, std::optional<double>> benchmark(T query)
{
    {
        int i = 5;
        while (i--) query();
    }
    std::vector<double> timings{};
    timings.reserve(30);
    std::optional<double> most_recent_result{};
    int i = 30;
    while (i--)
    {
        auto start = std::chrono::steady_clock::now();
        auto result = query();
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> elapsed = end - start;
        timings.push_back(elapsed.count());
        if (i == 0) most_recent_result = result;
    }
    return std::pair{timings, most_recent_result};
}

double median(std::vector<double>& timings)
{
    std::sort(timings.begin(), timings.end());
    return (timings.at(14) + timings.at(15)) / 2;
}

void display_result(const double median, const std::optional<double>& result)
{
    std::cout << "Took a median time of " << median << " miliseconds." << std::endl;
    if (!result.has_value())
    {
        std::cout << "Returned nullopt, no matching rows." << std::endl;
    } else 
    {
        std::cout << "Average: " << result.value() << std::endl;
    }
}

int main()
{
    EmployeeDataset employee_dataset = generate_employee_dataset(1'000'000, 50, MatchOrder::Mixed);
    auto query_row = [&](){ return average_salary_row(employee_dataset.rows); };
    auto query_col = [&](){ return average_salary_col(employee_dataset.columns); };
    auto query_col_branchless = [&](){ return average_salary_col_branchless(employee_dataset.columns); };
    auto query_pipeline = [&](){ return execute_pipeline(employee_dataset.columns, 16'384 ); };
    auto time_result_row = benchmark(query_row);
    auto time_result_col = benchmark(query_col);
    auto time_result_col_branchless = benchmark(query_col_branchless);
    auto time_result_pipeline = benchmark(query_pipeline);
    auto median_row = median(time_result_row.first);
    auto median_col = median(time_result_col.first);
    auto median_col_branchless = median(time_result_col_branchless.first);
    auto median_pipeline = median(time_result_pipeline.first);
    std::cout << "Result for average_salary_row: " << std::endl;
    display_result(median_row, time_result_row.second);
    std::cout << "Result for average_salary_col: " << std::endl;
    display_result(median_col, time_result_col.second);
    std::cout << "Result for average_salary_col_branchless: " << std::endl;
    display_result(median_col_branchless, time_result_col_branchless.second);
    std::cout << "Result for execute_pipeline: " << std::endl;
    display_result(median_pipeline, time_result_pipeline.second);
}
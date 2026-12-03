
#include "batch.hpp"
#include "query.hpp"
#include "storage.hpp"

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <limits>
#include <optional>
#include <stdexcept>

constexpr std::size_t batch_sizes[] = {1, 3, 128, 1024};

void test_pipeline(
    std::initializer_list<Employee> employees,
    std::optional<double> expected)
{
    ColumnStore cs;

    for (const Employee& employee : employees)
    {
        cs.insert(employee);
    }

    // Verify the original implementation.
    assert(average_salary_col(cs) == expected);

    // Verify multiple batch sizes.
    for (std::size_t batch_size : batch_sizes)
    {
        auto result = execute_pipeline(cs, batch_size);

        assert(result == expected);
        assert(result == average_salary_col(cs));
    }
}

int main()
{
    // Multiple qualifying employees.
    test_pipeline({
        {1, 25, 60000},
        {2, 32, 85000},
        {3, 41, 110000}
    }, 97500.0);

    // Empty store.
    test_pipeline({}, std::nullopt);

    // No qualifying employees.
    test_pipeline({
        {1, 20, 60000},
        {2, 25, 85000},
        {3, 30, 90000}
    }, std::nullopt);

    // Exactly one qualifying employee.
    test_pipeline({
        {1, 22, 60000},
        {2, 45, 110000}
    }, 110000.0);

    // All employees qualify.
    test_pipeline({
        {1, 31, 60000},
        {2, 32, 80000},
        {3, 33, 100000}
    }, 80000.0);

    // A rejected middle batch must not hide the qualifying partial final batch.
    {
        ColumnStore cs;
        cs.insert({1, 35, 60'000});
        cs.insert({2, 40, 90'000});
        cs.insert({3, 25, 70'000});
        cs.insert({4, 30, 80'000});
        cs.insert({5, 45, 150'000});

        assert(execute_pipeline(cs, 2) == 100'000.0);
    }

    // 130 rows: tests multiple batches and partial final batches.
    {
        ColumnStore cs;

        for (std::size_t i = 0; i < 130; ++i)
        {
            cs.insert(Employee{
                static_cast<int32_t>(i),
                i % 2 == 0 ? 25 : 40,
                1000.0
            });
        }

        // Exactly 65 employees qualify.
        assert(average_salary_col(cs) == 1000.0);

        for (std::size_t batch_size : batch_sizes)
        {
            assert(execute_pipeline(cs, batch_size) == 1000.0);
        }

        // Batch size larger than the entire store.
        assert(execute_pipeline(
            cs, std::numeric_limits<std::size_t>::max()
        ) == 1000.0);

        // Zero batch size must throw.
        bool threw = false;

        try
        {
            execute_pipeline(cs, 0);
        }
        catch (const std::invalid_argument&)
        {
            threw = true;
        }

        assert(threw);
    }

    return 0;
}

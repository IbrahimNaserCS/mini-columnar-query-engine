#include "batch.hpp"
#include "storage.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <stdexcept>

void test_column_store_batch(const ColumnStore& columns)
{
    Batch batch;

    column_store_batch(batch, columns, 0, 2);
    assert(std::ranges::equal(batch.ages, std::array{24, 30}));
    assert(std::ranges::equal(batch.salaries, std::array{60'000.0, 70'000.0}));

    column_store_batch(batch, columns, 2, 3);
    assert(std::ranges::equal(batch.ages, std::array{41, 30, 32}));
    assert(std::ranges::equal(batch.salaries, std::array{85'000.0, 75'000.0, 90'000.0}));

    // Only two rows remain at offset 5.
    column_store_batch(batch, columns, 5, 3);
    assert(std::ranges::equal(batch.ages, std::array{45, 27}));
    assert(std::ranges::equal(batch.salaries, std::array{110'000.0, 65'000.0}));

    column_store_batch(batch, columns, columns.size(), 3);
    assert(batch.ages.empty());
    assert(batch.salaries.empty());

    bool threw = false;
    try
    {
        column_store_batch(batch, columns, columns.size() + 1, 3);
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }
    assert(threw);
}

void test_populate_indices(const ColumnStore& columns)
{
    Batch mixed;
    column_store_batch(mixed, columns, 1, 4);
    populate_indices(mixed);
    // Store rows 2 and 4 qualify. The two employees aged 30 are excluded.
    assert(std::ranges::equal(mixed.indices, std::array<std::size_t, 2>{1, 3}));

    Batch no_matches;
    column_store_batch(no_matches, columns, 0, 2);
    populate_indices(no_matches);
    assert(no_matches.indices.empty());

    Batch all_match;
    column_store_batch(all_match, columns, 4, 2);
    populate_indices(all_match);
    assert(std::ranges::equal(all_match.indices, std::array<std::size_t, 2>{0, 1}));
}

void test_batch_reuse(const ColumnStore& columns)
{
    Batch batch;
    column_store_batch(batch, columns, 4, 2);
    populate_indices(batch);
    assert(batch.indices.size() == 2);
    const auto selection_capacity = batch.indices.capacity();

    column_store_batch(batch, columns, 0, 3);
    assert(std::ranges::equal(batch.ages, std::array{24, 30, 41}));
    assert(std::ranges::equal(batch.salaries, std::array{60'000.0, 70'000.0, 85'000.0}));
    assert(batch.indices.empty());
    assert(batch.indices.capacity() == selection_capacity);

    populate_indices(batch);
    assert(std::ranges::equal(batch.indices, std::array<std::size_t, 1>{2}));
    assert(batch.indices.capacity() == selection_capacity);
}

void test_vectorized_aggregate(const ColumnStore& columns)
{
    Batch batch;
    column_store_batch(batch, columns, 1, 4);
    batch.indices = {1, 3};

    double salary_sum = 10'000.0;
    std::size_t count = 1;
    vectorized_aggregate(batch, salary_sum, count);
    assert(salary_sum == 185'000.0);
    assert(count == 3);

    batch.indices.clear();
    vectorized_aggregate(batch, salary_sum, count);
    assert(salary_sum == 185'000.0);
    assert(count == 3);
}

int main()
{
    ColumnStore columns;
    columns.insert({1, 24, 60'000.0});
    columns.insert({2, 30, 70'000.0});
    columns.insert({3, 41, 85'000.0});
    columns.insert({4, 30, 75'000.0});
    columns.insert({5, 32, 90'000.0});
    columns.insert({6, 45, 110'000.0});
    columns.insert({7, 27, 65'000.0});

    test_column_store_batch(columns);
    test_populate_indices(columns);
    test_batch_reuse(columns);
    test_vectorized_aggregate(columns);

    return 0;
}

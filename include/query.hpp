#pragma once

#include <optional>

#include "storage.hpp"
#include "batch.hpp"

std::optional<double> average_salary_row(const RowStore& row_store);

std::optional<double> average_salary_col(const ColumnStore& col_store);

std::optional<double> average_salary_col_branchless(const ColumnStore& col_store);

std::optional<double> execute_pipeline(const ColumnStore& col_store, const std::size_t batch_size);
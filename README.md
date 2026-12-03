# Mini Columnar Query Engine

An investigation into the tradeoffs between row-oriented and column-oriented storage. An initial step towards building deeper understanding of database internals as well as the choices that go into designing a database. Written in C++20.

## Current Implementation

Two classes, `RowStore` and `ColumnStore`. The former stores an `std::vector` internally of `Employee` structs, which include all the information needed to describe an employee. The latter stores 3 `std::vector` objects, each containing one column of the data. The three operations are `insert`, `get`, and `size`. 

## Memory Layout Investigation

The size of the `Employee` struct is 16 bytes. Its alignment is 8 bytes, determined by the strictest alignment of the `double` it carries. In the `ColumnStore`, ages are separated by 4 bytes while salaries are spaced by 8 bytes. This contrasts from `RowStore`, where the gap is larger. 

## Design Decisions

The `ColumnStore::insert` function includes a try catch block. This is needed to maintain consistency between the three vectors. If one insertion succeeds, and another fails, the three will be inconsistent which is incoherent. 

## CSV Format

A CSV file must follow the following format:
- A header which matches exactly 'id,age,salary'
- Subsequent rows that match this formatting
- id and age are integers
- salary is a double

## Loader Behavior

The loader parses the CSV, and after validating it, returns an `std::vector<Employee>` containing the employees in the file.

## Query Execution

A simple query is currently supported in `query.hpp`, which calculates the average salary for employees older than 30. Both functions return a `std::optional<double>` which is useful in case there are no employees over the age of 30. The `average_salary_row` function requires pulling in all three columns. On the other hand, `average_salary_col` only requires two columns, id and age. 

## Vectorized Query Execution

Another way queries can be executed is by vectorized execution. Vectorized execution involves splitting the data into batches, and for each batch, computing an individual operator accross the entire batch. Each batch contains an `std::span` which provides a view into the columns. The execution pipeline which works for each batch is as follows: create the batch from the underlying `ColumnStore`, find the valid indices of the employees over 30, then add onto a running sum and count of valid employees. Finally, the averaging is done outside of that loop. The selection vector containing valid indices is reused in order to reduce memory usage. 

## Performance Benchmarking of Query Methods

As expected, as the size of the input grew, so did the time for query execution across all three queries. When varying selectivity, it appears that the row query was unaffected. The vectorized pipeline performed poorly at 50% selectivity. The row query compiled to having unconditional addition. The column query had conditional branching for filtering. Potentially due to constantly making incorrect branch predictions, the time was very slow. Both the column query and the vectorized pipeline benefitted form the data being grouped together, with employees under 30 being grouped together. This perhaps helped with the branch prediction, making predictions more predictable. Another change that showed a good speedup was accessing elements in the span of ages and salaries rather than using the `get_age()` and `get_salary()` functions. Interestingly, batch size had little to no effect on the runtime of the vectorized timeline. 

## Building and Testing

To build and test:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

To build and run the benchmark with Release optimizations:

```
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target benchmark
./build/release/benchmark
```

After editing the code, rebuild and run:

```
cmake --build build/release --target benchmark && ./build/release/benchmark
```


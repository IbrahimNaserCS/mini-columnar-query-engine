#include "storage.hpp"

#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>

template <typename Accessor>
void assert_out_of_range(Accessor access)
{
    bool exception_thrown = false;
    try
    {
        access();
    }
    catch (const std::out_of_range&)
    {
        exception_thrown = true;
    }
    assert(exception_thrown);
}

void test_out_of_range_access(const RowStore& rows, const ColumnStore& columns)
{
    const std::size_t row_end = rows.size();
    const std::size_t column_end = columns.size();
    assert_out_of_range([&] { rows.get(row_end); });
    assert_out_of_range([&] { columns.get(column_end); });
    assert_out_of_range([&] { columns.get_id(column_end); });
    assert_out_of_range([&] { columns.get_age(column_end); });
    assert_out_of_range([&] { columns.get_salary(column_end); });
}

int main()
{
    RowStore rows;
    ColumnStore columns;

    // Test 1: Empty stores
    assert(rows.size() == 0);
    assert(columns.size() == 0);
    test_out_of_range_access(rows, columns);

    // TODO: Test 2 - Insert three employees
    std::vector<Employee> employees;
    Employee employee_one { 1, 25, 60000 };
    Employee employee_two { 2, 32, 85000 };
    Employee employee_three { 3, 41, 110000 };
    employees.push_back(employee_one);
    employees.push_back(employee_two);
    employees.push_back(employee_three);
    rows.insert(employees[0]);
    rows.insert(employees[1]);
    rows.insert(employees[2]);
    columns.insert(employees[0]);
    columns.insert(employees[1]);
    columns.insert(employees[2]);

    // TODO: Test 3 - Check the sizes of both stores
    assert(rows.size() == 3);
    assert(columns.size() == 3);

    // TODO: Test 4 - Retrieve employees and verify their fields
    for (std::size_t i{}; i != employees.size(); ++i)
    {
        auto row = rows.get(i);
        auto col = columns.get(i);
        assert(row.id == employees[i].id);
        assert(row.age == employees[i].age);
        assert(row.salary == employees[i].salary);
        assert(col.id == employees[i].id);
        assert(col.age == employees[i].age);
        assert(col.salary == employees[i].salary);
    }

    // Test 5: Index size() is out of range for each accessor.
    test_out_of_range_access(rows, columns);

    std::cout << "All storage tests passed!\n";
}

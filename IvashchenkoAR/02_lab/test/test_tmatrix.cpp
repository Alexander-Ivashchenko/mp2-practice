#include "tmatrix.h"
#include <gtest/gtest.h>

TEST(TDynamicMatrix, can_create_matrix_with_positive_length)
{
    ASSERT_NO_THROW(TDynamicMatrix<int> m(5));
}

TEST(TDynamicMatrix, cant_create_too_large_matrix)
{
    ASSERT_ANY_THROW(TDynamicMatrix<int> m(MAX_MATRIX_SIZE + 1));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_negative_length)
{
    ASSERT_ANY_THROW(TDynamicMatrix<int> m(-5));
}

TEST(TDynamicMatrix, can_create_copied_matrix)
{
    TDynamicMatrix<int> m(5);
    ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
    TDynamicMatrix<int> m(3);
    m[0][0] = 1; m[0][1] = 2; m[0][2] = 3;
    m[1][1] = 4; m[1][2] = 5;
    m[2][2] = 6;

    TDynamicMatrix<int> exp(3);
    exp[0][0] = 1; exp[0][1] = 2; exp[0][2] = 3;
    exp[1][1] = 4; exp[1][2] = 5;
    exp[2][2] = 6;

    TDynamicMatrix<int> m1(m);
    ASSERT_EQ(m1, exp);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
    TDynamicMatrix<int> m(3);
    m[0][0] = 1; m[0][1] = 2; m[0][2] = 3;
    m[1][1] = 4; m[1][2] = 5;
    m[2][2] = 6;

    TDynamicMatrix<int> m1(m);
    m1[0][0] = 100; 

    TDynamicMatrix<int> exp(3);
    exp[0][0] = 1; exp[0][1] = 2; exp[0][2] = 3;
    exp[1][1] = 4; exp[1][2] = 5;
    exp[2][2] = 6;

    ASSERT_EQ(m, exp); 
}

TEST(TDynamicMatrix, can_get_size)
{
    TDynamicMatrix<int> m(3);
    ASSERT_EQ(3, m.size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
    TDynamicMatrix<int> m(3);
    m.at(1).at(1) = 42;
    ASSERT_EQ(42, m.at(1).at(1));
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
    TDynamicMatrix<int> m(3);
    ASSERT_ANY_THROW(m.at(-1).at(-1) = 0);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
    TDynamicMatrix<int> m(3);
    ASSERT_ANY_THROW(m.at(5).at(5) = 0);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
    TDynamicMatrix<int> m(3);
    m[0][0] = 5;
    ASSERT_NO_THROW(m = m);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
    TDynamicMatrix<int> m1(3), m2(3);
    m1[0][0] = 1;
    m2[0][0] = 2;

    m2 = m1;

    TDynamicMatrix<int> exp(3);
    exp[0][0] = 1;

    ASSERT_EQ(m2, exp);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
    TDynamicMatrix<int> m1(3), m2(5);
    m2 = m1;
    ASSERT_EQ(3, m2.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
    TDynamicMatrix<int> m1(3), m2(5);
    m1[0][0] = 7;

    m2 = m1;

    TDynamicMatrix<int> exp(3);
    exp[0][0] = 7;

    ASSERT_EQ(m2, exp);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
    TDynamicMatrix<int> m1(3), m2(3);

    m1[0][0] = 1; m1[0][1] = 2; m1[0][2] = 3;
    m2[0][0] = 1; m2[0][1] = 2; m2[0][2] = 3;

    ASSERT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
    TDynamicMatrix<int> m(3);
    ASSERT_TRUE(m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
    TDynamicMatrix<int> m1(3), m2(5);
    ASSERT_FALSE(m1 == m2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
    TDynamicMatrix<int> m1(3), m2(3);

    m1[0][0] = 1; m1[0][1] = 2; m1[0][2] = 3;
    m1[1][1] = 4; m1[1][2] = 5;
    m1[2][2] = 6;

    m2[0][0] = 2; m2[0][1] = 2; m2[0][2] = 2;
    m2[1][1] = 2; m2[1][2] = 2;
    m2[2][2] = 2;

    TDynamicMatrix<int> exp(3);
    exp[0][0] = 3; exp[0][1] = 4; exp[0][2] = 5;
    exp[1][1] = 6; exp[1][2] = 7;
    exp[2][2] = 8;

    ASSERT_EQ(m1 + m2, exp);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
    TDynamicMatrix<int> m1(3), m2(5);
    ASSERT_ANY_THROW(m1 + m2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
    TDynamicMatrix<int> m1(3), m2(3);

    m1[0][0] = 5; m1[0][1] = 6; m1[0][2] = 7;
    m1[1][1] = 8; m1[1][2] = 9;
    m1[2][2] = 10;

    m2[0][0] = 1; m2[0][1] = 2; m2[0][2] = 3;
    m2[1][1] = 4; m2[1][2] = 5;
    m2[2][2] = 6;

    TDynamicMatrix<int> exp(3);
    exp[0][0] = 4; exp[0][1] = 4; exp[0][2] = 4;
    exp[1][1] = 4; exp[1][2] = 4;
    exp[2][2] = 4;

    ASSERT_EQ(m1 - m2, exp);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
    TDynamicMatrix<int> m1(3), m2(5);
    ASSERT_ANY_THROW(m1 - m2);
}

TEST(TDynamicMatrix, can_multiply_matrices_with_equal_size)
{
    TDynamicMatrix<int> m1(3), m2(3);

    
    m1[0][0] = 1; m1[0][1] = 1; m1[0][2] = 1;
    m1[1][1] = 1; m1[1][2] = 1;
    m1[2][2] = 1;

    m2[0][0] = 1; m2[0][1] = 1; m2[0][2] = 1;
    m2[1][1] = 1; m2[1][2] = 1;
    m2[2][2] = 1;

    
    TDynamicMatrix<int> exp(3);
    exp[0][0] = 1; exp[0][1] = 2; exp[0][2] = 3;
    exp[1][1] = 1; exp[1][2] = 2;
    exp[2][2] = 1;

    ASSERT_EQ(m1 * m2, exp);
}

TEST(TDynamicMatrix, cant_multiply_matrices_with_not_equal_size)
{
    TDynamicMatrix<int> m1(3), m2(5);
    ASSERT_ANY_THROW(m1 * m2);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_vector_of_matching_size)
{
    TDynamicMatrix<int> m(3);
 
    m[0][0] = 1; m[0][1] = 1; m[0][2] = 1;
    m[1][1] = 1; m[1][2] = 1;
    m[2][2] = 1;

    TDynamicVector<int> x(3);
    x[0] = 1; x[1] = 1; x[2] = 1;

    TDynamicVector<int> exp(3);
    exp[0] = 3; exp[1] = 2; exp[2] = 1;

    ASSERT_EQ(m * x, exp);
}

TEST(TDynamicMatrix, cant_multiply_matrix_by_vector_of_nonmatching_size)
{
    TDynamicMatrix<int> m(3);
    TDynamicVector<int> x(5);
    ASSERT_ANY_THROW(m * x);
}
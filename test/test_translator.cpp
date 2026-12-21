#include <gtest.h>
#include "translator.h"

TEST(TTranslator, can_add)
{
	TTranslator f("1+2");

	EXPECT_EQ(0, f.formulaConverter());
	EXPECT_STREQ("1 2 +", f.getPostfix());
	EXPECT_EQ(3.0, f.formulaCalculator());
}

TEST(TTranslator, can_calculate_with_brackets)
{
	TTranslator f("1+2*(3-2)-4");
	int brackets[MaxLength];

	EXPECT_EQ(0, f.formulaChecker(brackets, MaxLength));
	EXPECT_EQ(0, f.formulaConverter());
	EXPECT_STREQ("1 2 3 2 -*+4 -", f.getPostfix());
	EXPECT_DOUBLE_EQ(-1.0, f.formulaCalculator());
}

TEST(TTranslator, cant_calculate_unbalanced_brackets)
{
	TTranslator f("(((1+23)*1-22)+5)*2-(7");
	int brackets[MaxLength];

	EXPECT_EQ(1, f.formulaChecker(brackets, MaxLength));
	ASSERT_ANY_THROW(f.formulaConverter());
	ASSERT_ANY_THROW(f.formulaCalculator());
}

TEST(TTranslator, cant_division_by_zero)
{
	TTranslator f("1+2/(3-3)");

	EXPECT_EQ(0, f.formulaConverter());
	EXPECT_STREQ("1 2 3 3 -/+", f.getPostfix());
	ASSERT_ANY_THROW(f.formulaCalculator());
}

TEST(TTranslator, cant_calculate_with_double_operator)
{
	TTranslator f("1++1");

	ASSERT_ANY_THROW(f.formulaConverter());
	ASSERT_ANY_THROW(f.formulaCalculator());
}

TEST(TTranslator, can_calculate_floating_point_numbers)
{
	TTranslator f("(2.5 + 1.5) * 2");

	EXPECT_EQ(8.0, f.formulaCalculator());
}

TEST(TTranslator, cant_create_too_large_formula) 
{
	std::string s(MaxLength, '1');
	ASSERT_ANY_THROW(TTranslator f(s.c_str()));
}

TEST(TTranslator, can_record_bracket_pos)
{
	TTranslator f(")(1+2");
	int brackets[MaxLength];
	int errors = f.formulaChecker(brackets, MaxLength);

	EXPECT_EQ(1, errors == 2 && brackets[0] == 1 && brackets[1] == 2);
}

TEST(TTranslator, throws_when_invalid_numbers) 
{
	TTranslator f1("1.5.5 + 2");
	TTranslator f2("67. + 3");
	TTranslator f3(".5 + 2");

	ASSERT_ANY_THROW(f1.formulaConverter());
	ASSERT_ANY_THROW(f2.formulaConverter());
	ASSERT_ANY_THROW(f3.formulaConverter());
}

TEST(TTranslator, throws_when_error_operator_or_brackets) 
{
	TTranslator f1("(1 + 2)3");
	TTranslator f2("2(56 + 63)");
	TTranslator f3("128 + () + 64");
	TTranslator f4("32 + 16 *");
	TTranslator f5("/ 8 + 4");

	ASSERT_ANY_THROW(f1.formulaConverter());
	ASSERT_ANY_THROW(f2.formulaConverter());
	ASSERT_ANY_THROW(f3.formulaConverter());
	ASSERT_ANY_THROW(f4.formulaConverter());
	ASSERT_ANY_THROW(f5.formulaConverter());
}

TEST(TTranslator, throws_unknown_char)
{
	TTranslator f("1 + a * 2");

	ASSERT_ANY_THROW(f.formulaConverter());
}

TEST(TTranslator, spaces_correctly)
{
	TTranslator f("     ( ( 10 + 20   ) / ( 3    * 2 ) ) - 1.5  ");
	TTranslator f1("");
	TTranslator f2("     ");

	EXPECT_EQ(0, f.formulaChecker());
	EXPECT_EQ(3.5, f.formulaCalculator());
	ASSERT_ANY_THROW(f1.formulaConverter());
	ASSERT_ANY_THROW(f2.formulaConverter());
}

TEST(TTranslator, single_number)
{
	TTranslator f("42");
	TTranslator f1("6.7 ");

	EXPECT_EQ(42, f.formulaCalculator());
	EXPECT_EQ(6.7, f1.formulaCalculator());
}

TEST(TTranslator, insignificant_zeros)
{
	TTranslator f("00007 + 00.00 * 5");

	ASSERT_ANY_THROW(f.formulaCalculator());
}
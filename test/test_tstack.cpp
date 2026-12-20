#include <gtest.h>
#include "stack.h"

TEST(TStack, can_create_stack)
{
	TStack<int> s;

	EXPECT_EQ(1, s.getMemSize() == MaxMemSize && s.isEmpty());
}

TEST(TStack, can_clear_stack)
{
	const int sz = 200;
	TStack<int> s(sz);
	for (int i = 0; i < sz; ++i) s.Put(i + 1);
	s.clear();

	EXPECT_EQ(1, s.getSize() == 0 && s.isEmpty());
}

TEST(TStack, throws_when_create_stack_with_invalid_size)
{
	ASSERT_ANY_THROW(TStack<int> s1(0));
	ASSERT_ANY_THROW(TStack<int> s2(-5));
	ASSERT_ANY_THROW(TStack<int> s3(MAX_STACK_SIZE + 1));
}

TEST(TStack, can_create_copied_stack)
{
	TStack<int> s;

	ASSERT_NO_THROW(TStack<int> s1(s));
}

TEST(TStack, copied_stack_equal_to_source_one)
{
	const int sz = 200;
	TStack<int> s(sz);
	for (int i = 0; i < sz; ++i) s.Put(i + 1);
	TStack<int> s1(s);

	EXPECT_EQ(s, s1);
}

TEST(TStack, copied_stack_has_its_own_memory)
{
	const int sz = 200;
	TStack<int> s(sz);
	for (int i = 0; i < sz; ++i) s.Put(i + 1);
	TStack<int> s1(s);
	s1.top() = 54;

	EXPECT_EQ(1, s1.top() == 54 && s.top() == sz);
}

TEST(TStack, can_put_and_get_element)
{
	const int sz = 200;
	TStack<int> s(sz);
	for (int i = 0; i < sz; ++i) s.Put(i + 1);

	bool check = 0;
	if (s.top() != sz || s.getSize() != sz) check = 1;
	for (int i = sz; i > 0; --i)
		if (s.Get() != i)
			check = 1;
	EXPECT_EQ(0, check);
}

TEST(TStack, throws_when_put_in_full_stack)
{
	const int sz = 200;
	TStack<int> s(sz);
	for (int i = 0; i < sz; ++i) s.Put(i + 1);

	ASSERT_ANY_THROW(s.Put(32));
}

TEST(TStack, throws_when_get_or_top_from_empty_stack)
{
	TStack<int> s(10);

	ASSERT_ANY_THROW(s.Get());
	ASSERT_ANY_THROW(s.top());
}
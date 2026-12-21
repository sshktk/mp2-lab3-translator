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


TEST(TQueue, can_create)
{
	const int sz = 10;
	TQueue<int> q(sz);
	for (int i = 0; i < sz; ++i)
		q.Put(i + 1);

	bool check = (!q.isFull() || q.top() != 1 || q.getSize() != sz);
	for (int i = 0; i < sz; ++i)
		if (q.Get() != i + 1)
			check = true;

	EXPECT_EQ(true, !check && q.isEmpty());
}

TEST(TQueue, cycle_queue)
{
	TQueue<int> q(3);
	q.Put(1);
	q.Put(2);
	q.Put(3);

	EXPECT_EQ(1, q.Get());
	EXPECT_EQ(2, q.Get());

	q.Put(4);
	q.Put(5);

	EXPECT_EQ(true, q.isFull() && q.Get() == 3 && q.Get() == 4 && q.Get() == 5 && q.isEmpty());
}

TEST(TQueue, throws_when_full_or_empty)
{
	TQueue<int> q(2);
	ASSERT_ANY_THROW(q.Get());
	ASSERT_ANY_THROW(q.top());

	q.Put(1);
	q.Put(2);
	ASSERT_ANY_THROW(q.Put(3));
}

TEST(TQueue, can_copy_and_move_queue)
{
	TQueue<int> q1(4);
	q1.Put(10);
	q1.Put(20);
	q1.Put(30);

	TQueue<int> q2(q1);
	TQueue<int> q3;
	q3 = std::move(q2);

	EXPECT_EQ(true, q1 == q3 && q2.isEmpty());
}

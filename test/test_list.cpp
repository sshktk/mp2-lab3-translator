#include <gtest.h>
#include "list.h"

TEST(TList, can_create_list)
{
	TList<int> l;

	EXPECT_EQ(1, l.getHead() == nullptr && l.getSize() == 0 && l.isEmpty());
}

TEST(TList, can_clear_list)
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushFront(i + 1);
	l.clear();

	EXPECT_EQ(1, l.getHead() == nullptr && l.getSize() == 0 && l.isEmpty());
}

TEST(TList, can_create_copied_list)
{
	TList<int> l;

	ASSERT_NO_THROW(TList<int> l1(l));
}

TEST(TList, copied_list_is_equal_to_source_one)
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushFront(i + 1);
	TList<int> l1(l);

	EXPECT_EQ(l, l1);
}

TEST(TList, copied_list_has_its_own_memory)
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushFront(i + 1);

	TList<int> l1(l);
	l1.top() = 67;

	EXPECT_EQ(1, l1.top() == 67 && l.top() == 10);
}

TEST(TList, can_push_and_get_top)
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushFront(i + 1);

	EXPECT_EQ(10, l.top());
	EXPECT_EQ(10, l.getSize());
}

TEST(TList, can_push_back) 
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushBack(i + 1);
	bool check = 0;
	if (l.getSize() != 10 || l.top() != 1) check = 1;
	Node<int>* temp = l.getHead();
	for (int i = 0; i < 10; ++i) {
		if (temp == nullptr || temp->data != i + 1) {
			check = 1;
			break;
		}
		temp = temp->next;
	}
	EXPECT_EQ(0, check);
}

TEST(TList, can_pop)
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushFront(i + 1);
	l.popFront();

	EXPECT_EQ(9, l.top());
	EXPECT_EQ(9, l.getSize());
}

TEST(TList, cant_pop_or_top_on_empty_list)
{
	TList<int> l;

	ASSERT_ANY_THROW(l.top());
	ASSERT_ANY_THROW(l.popFront());
}

TEST(TList, can_assign_list_to_itself)
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushBack(i + 1);

	ASSERT_NO_THROW(l = l);

	bool check = 0;
	Node<int>* temp = l.getHead();
	for (int i = 0; i < 10; ++i) {
		if (temp == nullptr || temp->data != i + 1) {
			check = 1;
			break;
		}
		temp = temp->next;
	}
	EXPECT_EQ(0, check);
}

TEST(TList, can_assign_list_of_equal_size)
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushBack(i + 1);
	TList<int> l1;

	ASSERT_NO_THROW(l1 = l);
	EXPECT_EQ(l1, l);
}

TEST(TList, can_move_list_using_move_constructor)
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushBack(i + 1);
	TList<int> l1(std::move(l));

	bool check = 0;
	if (l1.getSize() != 10 || l.getSize() != 0 || !l.isEmpty()) check = 1;
	Node<int>* temp = l1.getHead();
	for (int i = 0; i < 10; ++i) {
		if (temp == nullptr || temp->data != i + 1) {
			check = 1;
			break;
		}
		temp = temp->next;
	}
	EXPECT_EQ(0, check);
}

TEST(TList, can_move_list_using_move_operator)
{
	TList<int> l;
	for (int i = 0; i < 10; ++i) l.pushBack(i + 1);
	TList<int> l1;
	l1.pushBack(21);
	l1 = std::move(l);

	bool check = 0;
	if (l1.getSize() != 10 || l.getSize() != 0 || !l.isEmpty()) check = 1;
	Node<int>* temp = l1.getHead();
	for (int i = 0; i < 10; ++i) {
		if (temp == nullptr || temp->data != i + 1) {
			check = 1;
			break;
		}
		temp = temp->next;
	}
	EXPECT_EQ(0, check);
}

TEST(TList, can_insert_and_erase_after) 
{
	TList<int> l;
	l.pushBack(67);
	l.pushBack(874);

	l.insertAfter(l.getHead(), 54);
	l.eraseAfter(l.getHead());

	EXPECT_EQ(true, l.getSize() == 2 && l.top() == 67 && l.getHead()->next->data == 874);
}

TEST(TList, throws_insert_and_erase_after_invalid_prev)
{
	TList<int> l;
	l.pushBack(67);

	ASSERT_ANY_THROW(l.insertAfter(nullptr, 874));
	ASSERT_ANY_THROW(l.eraseAfter(nullptr));
	ASSERT_ANY_THROW(l.eraseAfter(l.getHead()));
}

TEST(TList, task15)
{
	TList<int> l;
	l.pushBack(1);
	l.pushBack(2);
	EXPECT_EQ(false, hasCycle(l.getHead()));

	Node<int>* n1 = new Node<int>(1);
	Node<int>* n2 = new Node<int>(2);
	Node<int>* n3 = new Node<int>(3);
	n1->next = n2;
	n2->next = n3;
	n3->next = n2;

	bool check = hasCycle(n1);
	n3->next = nullptr;
	delete n1;
	delete n2;
	delete n3;

	EXPECT_EQ(true, check);
}
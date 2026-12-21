#include <stddef.h>

#include "unity.h"
#include "buffer.h"

#define TEST_CAPACITY 3

static buffer *b;

void setUp()
{
	b = buffer_create(TEST_CAPACITY);
	TEST_ASSERT_NOT_NULL(b);
}

void tearDown()
{
	buffer_free(b);
	b = NULL;
}

void test_new_buffer_is_empty()
{
	TEST_ASSERT_EQUAL_UINT(0, buffer_size(b));
	TEST_ASSERT_NULL(buffer_get(b, 0));
}

void test_create_zero_capacity()
{
	TEST_ASSERT_NULL(buffer_create(0));
}

void test_push_when_full()
{
	TEST_ASSERT_TRUE(buffer_push(b, 1.0f));
	TEST_ASSERT_TRUE(buffer_push(b, 2.0f));
	TEST_ASSERT_TRUE(buffer_push(b, 3.0f));
	TEST_ASSERT_FALSE(buffer_push(b, 4.0f));
	TEST_ASSERT_EQUAL_UINT(TEST_CAPACITY, buffer_size(b));
}

void test_get_points_into_data()
{
	buffer_push(b, 1.5f);
	buffer_push(b, 2.5f);

	TEST_ASSERT_EQUAL_PTR(buffer_data(b), buffer_get(b, 0));
	TEST_ASSERT_EQUAL_PTR(buffer_data(b) + 1, buffer_get(b, 1));
	TEST_ASSERT_NULL(buffer_get(b, 2));
}

void test_average()
{
	buffer_push(b, 1.0f);
	buffer_push(b, 2.0f);
	buffer_push(b, 4.0f);

	TEST_ASSERT_FLOAT_WITHIN(0.0001f, 2.3333f, buffer_average(b));
}

void test_average_empty()
{
	TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.0f, buffer_average(b));
}

int main(void)
{
	UNITY_BEGIN();

	RUN_TEST(test_new_buffer_is_empty);
	RUN_TEST(test_create_zero_capacity);
	RUN_TEST(test_push_when_full);
	RUN_TEST(test_get_points_into_data);
	RUN_TEST(test_average);
	RUN_TEST(test_average_empty);

	return UNITY_END();
}

#include <stddef.h>
#include <string.h>

#include "unity.h"
#include "reader.h"

static const char *fake_data;
static size_t fake_pos;
static int fake_calls;
static size_t fake_last_size;
static int fake_fail_on_call;

static int fake_read(char *buf, size_t size)
{
	fake_calls++;
	fake_last_size = size;

	if (fake_calls == fake_fail_on_call) {
		return -1;
	}

	size_t left = strlen(fake_data) - fake_pos;
	size_t n = left < size ? left : size;
	memcpy(buf, fake_data + fake_pos, n);
	fake_pos += n;
	return (int)n;
}

void setUp()
{
	fake_data = "";
	fake_pos = 0;
	fake_calls = 0;
	fake_last_size = 0;
	fake_fail_on_call = 0;
}

void tearDown()
{

}

void test_count_lines()
{
	fake_data = "one\ntwo\nthree\n";

	TEST_ASSERT_EQUAL_INT(3, count_lines(fake_read));
	TEST_ASSERT_EQUAL_INT(3, fake_calls);
	TEST_ASSERT_EQUAL_UINT(READER_CHUNK_SIZE, fake_last_size);
}

void test_count_lines_empty()
{
	TEST_ASSERT_EQUAL_INT(0, count_lines(fake_read));
	TEST_ASSERT_EQUAL_INT(1, fake_calls);
}

void test_count_lines_read_error()
{
	fake_data = "one\ntwo\nthree\nfour\n";
	fake_fail_on_call = 2;

	TEST_ASSERT_EQUAL_INT(-1, count_lines(fake_read));
	TEST_ASSERT_EQUAL_INT(2, fake_calls);
}

void test_total_bytes()
{
	fake_data = "hello world";

	TEST_ASSERT_EQUAL_INT(11, total_bytes(fake_read));
	TEST_ASSERT_EQUAL_INT(3, fake_calls);
}

void test_total_bytes_exact_chunk()
{
	fake_data = "12345678";

	TEST_ASSERT_EQUAL_INT(8, total_bytes(fake_read));
	TEST_ASSERT_EQUAL_INT(2, fake_calls);
}

void test_total_bytes_read_error()
{
	fake_fail_on_call = 1;

	TEST_ASSERT_EQUAL_INT(-1, total_bytes(fake_read));
	TEST_ASSERT_EQUAL_INT(1, fake_calls);
}

int main(void)
{
	UNITY_BEGIN();

	RUN_TEST(test_count_lines);
	RUN_TEST(test_count_lines_empty);
	RUN_TEST(test_count_lines_read_error);
	RUN_TEST(test_total_bytes);
	RUN_TEST(test_total_bytes_exact_chunk);
	RUN_TEST(test_total_bytes_read_error);

	UNITY_END();

	return 0;
}

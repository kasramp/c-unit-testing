#include <stdlib.h>

#include "buffer.h"

struct buffer {
	float *data;
	size_t size;
	size_t capacity;
};

buffer *buffer_create(size_t capacity)
{
	if (capacity == 0) {
		return NULL;
	}

	buffer *b = malloc(sizeof(*b));
	if (b == NULL) {
		return NULL;
	}

	b->data = calloc(capacity, sizeof(*b->data));
	if (b->data == NULL) {
		free(b);
		return NULL;
	}

	b->size = 0;
	b->capacity = capacity;
	return b;
}

void buffer_free(buffer *b)
{
	if (b == NULL) {
		return;
	}

	free(b->data);
	free(b);
}

bool buffer_push(buffer *b, float value)
{
	if (b->size == b->capacity) {
		return false;
	}

	b->data[b->size++] = value;
	return true;
}

size_t buffer_size(const buffer *b)
{
	return b->size;
}

const float *buffer_data(const buffer *b)
{
	return b->data;
}

const float *buffer_get(const buffer *b, size_t index)
{
	return index < b->size ? &b->data[index] : NULL;
}

float buffer_average(const buffer *b)
{
	if (b->size == 0) {
		return 0.0f;
	}

	float sum = 0.0f;
	for (size_t i = 0; i < b->size; i++) {
		sum += b->data[i];
	}

	return sum / (float)b->size;
}

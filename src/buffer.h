#ifndef BUFFER_H
#define BUFFER_H

#include <stdbool.h>
#include <stddef.h>

typedef struct buffer buffer;

buffer *buffer_create(size_t capacity);
void buffer_free(buffer *b);
bool buffer_push(buffer *b, float value);
size_t buffer_size(const buffer *b);
const float *buffer_data(const buffer *b);
const float *buffer_get(const buffer *b, size_t index);
float buffer_average(const buffer *b);

#endif

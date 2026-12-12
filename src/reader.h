#ifndef READER_H
#define READER_H

#include <stddef.h>

#define READER_CHUNK_SIZE 8

/*
 * Fills buf with up to size bytes.
 * Returns the number of bytes read, 0 at the end of data, -1 on error.
 */
typedef int (*read_fn)(char *buf, size_t size);

int count_lines(read_fn read_data);
int total_bytes(read_fn read_data);

#endif

#include "reader.h"

int count_lines(read_fn read_data)
{
	char buf[READER_CHUNK_SIZE];
	int lines = 0;
	int n;

	while ((n = read_data(buf, sizeof(buf))) > 0) {
		for (int i = 0; i < n; i++) {
			if (buf[i] == '\n') {
				lines++;
			}
		}
	}

	return n < 0 ? -1 : lines;
}

int total_bytes(read_fn read_data)
{
	char buf[READER_CHUNK_SIZE];
	int total = 0;
	int n;

	while ((n = read_data(buf, sizeof(buf))) > 0) {
		total += n;
	}

	return n < 0 ? -1 : total;
}

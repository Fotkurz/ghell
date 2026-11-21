#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>

char *ghell_read_line(void);

char **ghell_split_line(char *line);

char *ghell_read_line_v2(void);

// ghell_split_string splits str into an arra of chunk_size. out_count is 
// is the number of elements of the resulting array.
char **ghell_split_string(char * str, size_t chunk_size, size_t *out_count);

#endif
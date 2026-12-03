#include <stdio.h>

int main() {
	fprintf(stdout, "hello world\n");
	// open file to write
	FILE *out = fopen("subdir/file.txt", "w");
	if (out == NULL) {
		fprintf(stderr, "ERROR can't open file.txt");
		return 1;
	}
	fprintf(out, "i can write if in files");
	// close file
	fclose(out); out = NULL;
	return 0;
}

#include <stdio.h>

int main() {
	fprintf(stdout, "type name of file: ");
	char filename[64];

	if (fscanf(stdin, "%64s", filename) != 1) {
		fprintf(stderr, "ERROR of typing name of file\n");
		return 1;
	}

	// fprintf(stdout, "Name of file: \"%s\"\n", filename);
	
	FILE *in = fopen(filename, "r");
	if (in == NULL) {
		fprintf(stderr,
			"ERROR can't open file \"%s\" to read it!\n",
			filename);
		return 2;
	}
	
	fprintf(stdout, "\"%s\" contains:\n", filename);

	char line[256];
	while (fgets(line, 256, in) != NULL) {
		fprintf(stdout, line);
	}

	fclose(in); in = NULL;

	return 0;
}

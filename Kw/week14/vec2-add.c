#include "vec2.h"
#include <stdio.h>

int main() {
	fprintf(stdout, "type cords of vector:\n");
	vec2 v;
	fprintf(stdout, ".x = ");
	if (fscanf(stdin, "%lf", &v.x) != 1) {
		return 1;
	}
	fprintf(stdout, ".y = ");
	if (fscanf(stdin, "%lf", &v.y) != 1) {
		return 2;
	}

	FILE *f = fopen("cords.dat", "a+b");
	if (f == NULL) {return 3;}
	
	fprintf(stdout, "cudsor before writing: %ld\n",
		ftell(f));
	fwrite(&v, sizeof(v), 1, f);
	fprintf(stdout, "cudsor after writing: %ld\n",
		ftell(f));
	fflush(f);
	rewind(f);
	fprintf(stdout, "cudsor after rewind: %ld\n",
		ftell(f));
	
	double l = 0.0;
	while (fread(&v, sizeof(v), 1, f)) {
		l += vec2_len(v);
	}
	fprintf(stdout, "length of all way: %lf\n", l);
	fclose(f); f = NULL;
	return 0;
}

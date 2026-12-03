#include "vec2.h"
#include <stdio.h>

int main() {
	FILE *f = fopen("cords.dat", "rb");
	if (f == NULL) {return 1;}

	vec2 v;
	while (fread(&v, sizeof(v), 1, f)) {
		fprintf(stdout, 
			"x: %lf y: %lf l: %lf\n",
			v.x, v.y, vec2_len(v));
	}
	fclose(f); f = NULL;
	return 0;
}

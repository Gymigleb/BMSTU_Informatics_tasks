#include <stdio.h>
#include <stdlib.h>

typedef struct {
	char name[64];
	float location;
} city;

typedef struct {
	city *cities;
	size_t cities_count;
} context;

void ctx_init(context *ctx) {
	ctx->cities = NULL;
	ctx->cities_count = 0u;
}

void ctx_deinit(context *ctx) {
	if (ctx->cities != NULL) {
		free(ctx->cities);
		ctx_init(ctx);
	}
}

void ctx_add_city(context *ctx) {
	fprintf(stdout, "type detales of city:\n");
	city c;
	
	fprintf(stdout, ".name = ");
	if (fscanf(stdin, "%s", c.name) != 1) {
		fprintf(stderr, "ERROR by typing name of city!\n");
		exit(1);
	}
	
	fprintf(stdout, ".location = ");
	if (fscanf(stdin, "%f", &c.location) != 1) {
		fprintf(stderr, "ERROR by typing location of city \"%s\"!\n", c.name);
		exit(2);
	}

	if (ctx->cities = realloc(ctx->cities,
		sizeof(city) * (ctx->cities_count + 1u))) {
		ctx->cities[ctx->cities_count] = c;
		ctx->cities_count += 1u;
	}
	else {
		fprintf(stderr, "ERROR by geting memory for city \"%s\"!\n", c.name);
		exit(3);
	}
}	

void ctx_save_cities(context *ctx) {
	FILE *out = fopen("cities.txt", "w");
	if (out == NULL) {
		fprintf(stderr, "ERROR by opening file \"cities.txt\" to write in it!\n");
		exit(4);
	}

	for (size_t i = 0u; i < ctx->cities_count; i++) {
		fprintf(out, "%s\t%f\n",
			ctx->cities[i].name,
			ctx->cities[i].location);
	}

	fclose(out); out = NULL;
}

int main() {
	context ctx;
	ctx_init(&ctx);
	ctx_add_city(&ctx);
	ctx_add_city(&ctx);
	ctx_save_cities(&ctx);
	ctx_deinit(&ctx);
	return 0;
}

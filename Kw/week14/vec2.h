#ifndef VEC2_H
#define VEC2_H

#include <math.h>

typedef struct {
	double x, y;
} vec2;

double vec2_len(vec2 v) {
	return sqrt(v.x * v.x + v.y * v.y);
}

#endif // VEC2_H

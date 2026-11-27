#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <Arduino.h>

#ifndef gs_h
#define gs_h

#define SIZE 30

extern int image[SIZE][SIZE];
extern int base[SIZE][SIZE];

static void read(void);
static void save(void);
double theta(void);

#endif
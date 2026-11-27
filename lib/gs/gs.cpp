#include "gs.h"

int image[SIZE][SIZE];
int base[SIZE][SIZE];

static void read(void)
{
  // add width, height and image as inputs
  int n, m;
  int width, height;
  if (scanf("P5\n%d %d\n255%*c", &width, &height) != 2)
    abort();
  if (width != SIZE || height != SIZE)
    abort();
  for (n = 0; n < SIZE; n++)
    for (m = 0; m < SIZE; m++)
      image[n][m] = getchar();
}

static void save(void)
{
  int n, m;
  FILE *stream;
  stream = fopen("save.pgm", "w");
  if (stream == NULL)
    abort();
  fprintf(stream, "P5\n%d %d\n255\n", SIZE, SIZE);
  for (n = 0; n < SIZE; n++)
    for (m = 0; m < SIZE; m++)
      putc(image[n][m], stream);
  fclose(stream);
}

double theta(void)
{
  int n, m;
  double size;
  double theta;
  double dx, dy;
  // double nx, ny;
  double sx, sy;

  sx = 0.0;
  sy = 0.0;
  for (n = 1; n < SIZE - 2; n++) {
    for (m = 1; m < SIZE - 2; m++) {

      dx = 0;
      dx -= image[n - 1][m - 1];
      dx -= image[n    ][m - 1] << 1;
      dx -= image[n + 1][m - 1];
      dx += image[n - 1][m + 1];
      dx += image[n    ][m + 1] << 1;
      dx += image[n + 1][m + 1];

      dy = 0;
      dy -= image[n - 1][m - 1];
      dy -= image[n - 1][m    ] << 1;
      dy -= image[n - 1][m + 1];
      dy += image[n + 1][m - 1];
      dy += image[n + 1][m    ] << 1;
      dy += image[n + 1][m + 1];

      size = sqrt(dx * dx + dy * dy);
      theta = atan2(dy, dx);
      theta = theta * 4.0;

      dx = cos(theta) * size;
      dy = sin(theta) * size;

      /* nx = dx * dx - dy * dy; */
      /* ny = (dx * dy) * 2.0; */
      /* printf("%f %f\n", nx, ny); */
      /* dx = nx; */
      /* dy = ny; */
      /* nx = dx * dx - dy * dy; */
      /* ny = (dx * dy) * 2.0; */
      /* printf("%f %f\n", nx, ny); */
      /* dx = nx; */
      /* dy = ny; */
      /* printf("\n"); */

      sx += dx;
      sy += dy;
    }
  }

  theta = atan2(-sy, sx) * 180.0 / M_PI;
  theta = theta / 4.0;
  //printf("%f %f %f\n", sx, sy, theta);

  return theta;
}
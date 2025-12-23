#include <stdlib.h>
#include "fractal.h"
#include "sg.h"

#define SIDE_DEFAULT  640

int main() {
  sg_open(SIDE_DEFAULT, SIDE_DEFAULT, BLACK, WHITE, "Recursive graphs");
  if (fitted_squares("Fitted squares", SIDE_DEFAULT, 24) == 0
      //&& autre_fractale(titre, taille, ordre_maximal) == 0
      //&& ...
      ) {
  }
  sg_close();
  return EXIT_SUCCESS;
}

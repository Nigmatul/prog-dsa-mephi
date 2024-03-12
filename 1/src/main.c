#include "matrix.h"
#include "additional.h"

int
main() {
	Matrix *m = matrixConstruct();
	if (m == NULL) {
		printf("\n<Error> Allocation failure.\n");
		return EALLOC;
	}
	
	int code = matrixInput(m);
	if (code != EXIT_SUCCESS) {
		matrixDestruct(m);
		return code;
	}

	Matrix *new = process(m);
	if (new == NULL) {
		printf("\n<Error> Allocation failure.\n");
		matrixDestruct(m);
		return EALLOC;
	}

	matrixOutput(m);
	matrixOutput(new);

	matrixDestruct(m);
	matrixDestruct(new);

	return EXIT_SUCCESS;
}

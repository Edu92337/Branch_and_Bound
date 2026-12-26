#include <iostream>
using namespace std;

#include "Data.h"
#include "hungarian.h"

int main(int argc, char** argv) {
	Data data(argc, argv[1]);
	data.read();

	size_t n = data.getDimension();

	double **cost = new double*[n];
	for (size_t i = 0; i < n; i++) {
		cost[i] = new double[n];
		for (size_t j = 0; j < n; j++) {
			cost[i][j] = data.getDistance(i + 1, j + 1);
		}
	}

	hungarian_problem_t p;
	int mode = HUNGARIAN_MODE_MINIMIZE_COST;
	hungarian_init(&p, cost, n, n, mode);

	double obj_value = hungarian_solve(&p);
	cout << "Obj. value: " << obj_value << endl;
	cout << p.num_cols<<" "<<p.num_rows<<endl;
	cout << "Assignment" << endl;
	hungarian_print_assignment(&p);
	hungarian_free(&p);
	for (size_t i = 0; i < n; i++) delete [] cost[i];
	delete [] cost;

	return 0;
}

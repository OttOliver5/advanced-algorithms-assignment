#include <cmath>
#include <string>
#include "FunctionApproximation.h"
#include <fstream>

using namespace std;


void FunctionApproximation::loadKnownValuesFromFile(string fileName) {
	ifstream fvalues(fileName);
	ValuePair valuepair;
	while (fvalues >> valuepair.input >> valuepair.output) {
		known_values.push_back(valuepair);
	};
	fvalues.close();
}


float FunctionApproximation::objective(std::vector<float> coefficients) {
	float sum_diff = 0;
	for (auto valuepair : known_values) {
		float x = valuepair.input;
		
		float y = sin(coefficients[0] * x + coefficients[1]) +
			      coefficients[2] * cos(coefficients[3] * x + coefficients[4]);
		float diff = (float)pow(y - valuepair.output, 2);
		sum_diff += diff;
	}
	return sum_diff;
}

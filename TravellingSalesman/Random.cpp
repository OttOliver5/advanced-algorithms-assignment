#include "Random.h"
#include <random>

using namespace std;

random_device rd;
mt19937 gen(rd());


float randomUniform(float min, float max) {
	uniform_real_distribution<float> dis(min, max);
	return dis(gen);
}


int randomUniform(int min, int max) {
	uniform_real_distribution<float> dis((float)min, (float)max + 1);
	return (int)dis(gen);
}


unsigned int randomUniform(unsigned int min, unsigned int max) {
	return (unsigned int)randomUniform((int)min, (int)max);
}


float randomUniform() {
	uniform_real_distribution<float> dis(0, 1);
	return dis(gen);
}


float randomNormal(float mean, float stddev) {
	normal_distribution<float> dis(mean, stddev);
	return dis(gen);
}
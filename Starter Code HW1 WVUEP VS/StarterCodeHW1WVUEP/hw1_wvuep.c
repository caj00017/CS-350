/**
 * @file hw1_wvuep.c
 * @brief calculates the annual rate of growth needed for WVU system enrollment to reach a specified target
 * @author Chris Jones
 */

#include "hw1_wvuep.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

const char* get_programmer_name(void) {
	return "Christopher Jones";
}

int prompt_target_enrollment(int target_year) {
	printf("Enter the enrollment target for the year %d:", target_year);

	// initialize target enrollment to 0
	int enrollment_target = 0;

	// assign input integer to enrollment_target, store conversion count for verification of numeric input
	int scans = scanf("%d", &enrollment_target);

	// check for invalid input (less than 0 or non-numeric)
	while (enrollment_target <= 0 || scans != 1) {

		// handle invalid input, clear input buffer
		while (getchar() != '\n');

		// receive new input
		puts("Invalid input. Try again.");
		scans = scanf("%d", &enrollment_target);
	}

	// return target enrollment
	return enrollment_target;
}

double calculate_growth_rate(int initial_enrollment, int target_enrollment, int initial_year, int target_year) {

	// declare annual growth rate
	double annual_growth_rate;

	// assign separate parts for the calculation, for the purpose of clarity
	double quotient = (double)target_enrollment / (double)initial_enrollment;
	double exponent = 1.0 / (target_year - initial_year);

	// perform calculation and assign to annual growth rate variable, then return
	annual_growth_rate = pow(quotient, exponent) - 1;
	return annual_growth_rate;
}

const char* get_growth_rate_description(double growth_rate) {

	// return an appropriate description depending on the growth rate
	if (growth_rate < 0) {
		return "negative";
	}
	else if (growth_rate < 0.01) {
		return "reasonable";
	}
	else if (growth_rate < 0.02) {
		return "ambitious";
	}
	else if (growth_rate < 0.04) {
		return "high";
	}
	else {
		return "unreasonable";
	}
}

void print_growth_rate(double growth_rate) {

	// convert growth rate to percentage form
	double percentage = growth_rate * 100;
	
	// get the description for the growth rate
	char* description = get_growth_rate_description(growth_rate);

	// print growth rate and description
	printf("The required annual rate of growth, %.1lf%%, is %s.", percentage, description);
}

int calculate_enrollment_estimate(int initial_enrollment, double growth_rate, int initial_year, int estimate_year) {

	// calculate enrollment estimate according to function parameters, then return
	double enrollment = initial_enrollment * pow(1 + growth_rate, estimate_year - initial_year);
	return (int)enrollment;
}

void print_enrollment_estimates(int initial_enrollment, double growth_rate, int initial_year, int end_year) {

	// loop for the specified amount of time
	for (int i = initial_year; i <= end_year; i++) {

		// calculate enrollment estimate from initial year to the current year
		int enrollment_estimate = calculate_enrollment_estimate(initial_enrollment, growth_rate, initial_year, i);

		// print out enrollment estimate for current year
		printf("%d enrollment estimate: %d\n", i, enrollment_estimate);
	}
}
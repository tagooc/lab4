#ifndef METHOD_H
#define METHOD_H

#include <string>

void basic();

void bisection_method(double a, double b, double ep, int max_N);

void add_string_to_table_bisection(std::string filename, int i, double a, double b, double c, double fc);

void simple_iteration(double x0, double eps, int max_iter);

void add_string_to_table_iteration(std::string filename, int i, double x_next, double fxn);

void newton_method(double x0, double ep, int max_iter);

void add_string_to_table_newton_method(std::string filename, int i, double x_next, double fxn, double delta);

#endif
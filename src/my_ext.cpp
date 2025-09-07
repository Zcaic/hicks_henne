#include <nanobind/eigen/dense.h>
#include <nanobind/nanobind.h>

#include <iostream>

#define PI 3.1415926535897932384626433832795

namespace nb = nanobind;
using namespace nb::literals;
using namespace std;
using vecd = Eigen::VectorXd;
using matd = Eigen::MatrixXd;

vecd hh_f1(nb::DRef<vecd> x)
{
    auto x_arr = x.array();
    vecd ret = x_arr.pow(0.25) * (1 - x_arr) * exp(-20 * x_arr);
    return ret;
}

vecd hh_fk(nb::DRef<vecd> x, double xk, int p = 3)
{
    auto x_arr = x.array();
    auto ek = log(0.5) / log(xk);
    vecd ret = pow((PI * pow(x.array(), ek)), p);
    return ret;
}

vecd hh_fn(nb::DRef<vecd> x, double alpha = 8.0, double beta = 10.0)
{
    auto x_arr = x.array();
    vecd ret = alpha * x_arr * (1 - x_arr) * exp(-beta * (1 - x_arr));
    return ret;
}

// int add(int a, int b=1) { return a + b; }

// void mul(nb::DRef<Eigen::MatrixXf> x,int b=2){
//     x*=b;
// }
// void mul(nb::DRef<Eigen::MatrixXd> x,int b=2){
//     x*=b;
// }

NB_MODULE(my_ext, m)
{
    m.def("hh_f1", &hh_f1, nb::arg("x"));
    m.def("hh_fk", &hh_fk, nb::arg("x"), nb::arg("xk"), nb::arg("p") = 3);
    m.def("hh_fn", &hh_fn, nb::arg("x"), nb::arg("alpha") = 8.0, nb::arg("beta") = 10.0);
    // m.def("add", &add,nb::arg("a"),nb::arg("b")=1,"This function adds two numbers and increments if only one is provided.");
    // m.def("mul",nb::overload_cast<nb::DRef<Eigen::MatrixXf>,int>(&mul),nb::arg("x"),nb::arg("b")=2,"This function mul a numbers to a matrix without copy.");
    // m.def("mul",nb::overload_cast<nb::DRef<Eigen::MatrixXd>,int>(&mul),nb::arg("x"),nb::arg("b")=2,"This function mul a numbers to a matrix without copy.");
}
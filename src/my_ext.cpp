#include <fmt/color.h>
#include <fmt/ostream.h>
#include <nanobind/eigen/dense.h>
#include <nanobind/nanobind.h>

#include <iostream>

#define PI 3.1415926535897932384626433832795

namespace nb = nanobind;
// using namespace nb::literals;
using namespace std;
using vecd = Eigen::VectorXd;
using matd = Eigen::MatrixXd;

namespace Mycolors
{
    const auto green = fmt::fg(fmt::terminal_color::bright_green) | fmt::emphasis::bold;
    const auto red = fmt::fg(fmt::terminal_color::bright_red) | fmt::emphasis::bold;
    const auto yellow = fmt::fg(fmt::terminal_color::bright_yellow) | fmt::emphasis::bold;
    const auto blue = fmt::fg(fmt::terminal_color::bright_blue) | fmt::emphasis::bold;
}

template <typename T>
void hh_f1(const vecd &x, Eigen::MatrixBase<T> &ret, const double height)
{
    auto x_arr = x.array();
    ret = height * (x_arr.pow(0.25) * (1 - x_arr) * exp(-20 * x_arr));
}

template <typename T>
void hh_fk(const vecd &x, Eigen::MatrixBase<T> &ret, const double height, const double xk, const int p = 3)
{
    auto x_arr = x.array();
    auto ek = log(0.5) / log(xk);

    ret = height * (pow(sin(PI * pow(x_arr, ek)), p));
}

template <typename T>
void hh_fn(const vecd &x, Eigen::MatrixBase<T> &ret, const double height, const double alpha = 8.0, const double beta = 10.0)
{
    auto x_arr = x.array();
    ret = height * (alpha * x_arr * (1 - x_arr) * exp(-beta * (1 - x_arr)));
}

matd hicks_henne(const nb::DRef<matd> coodinates, const nb::DRef<vecd> xk, const nb::DRef<vecd> heights, const int p = 3, const double alpha = 8.0, const double beta = 10.0)
{
    auto x = coodinates.col(0);
    auto y = coodinates.col(1);
    fmt::print(Mycolors::yellow, "{},{}\n", coodinates.rows(), coodinates.cols());

    int n = xk.rows();
    if (n != heights.rows())
    {
        fmt::print(Mycolors::red, "the size of pos and height must be equal.\n");
        exit(-1);
    }
    else
    {
        int num_coords = x.rows();
        matd fs(n, num_coords);
        // vecd fs(n);
        for (int i = 0; i < n; ++i)
        {
            auto line = fs.row(i);
            if (xk(i) == 0.0)
            {
                hh_f1(x, line, heights(i));
                fmt::print(Mycolors::yellow, "it is {},{}.\n", xk(i), heights(i));
            }
            else if (xk(i) == 1.0)
            {
                hh_fn(x, line, heights(i), alpha, beta);
                fmt::print(Mycolors::yellow, "it is {},{}.\n", xk(i), heights(i));
            }
            else
            {
                hh_fk(x, line, heights(i), xk(i), p);
                fmt::print(Mycolors::yellow, "it is {},{}.\n", xk(i), heights(i));
            }
        }
        vecd new_y = y.transpose() + fs.colwise().sum();
        // fmt::print(Mycolors::blue, "[[{}]]\n", fmt::streamed(per));
        // fmt::print(Mycolors::blue, "[[{}]]\n", fmt::streamed(new_y));
        // fmt::print(Mycolors::blue, "[[{}]]\n", fmt::streamed(new_y));
        // fmt::print(Mycolors::blue, "{},{}.\n", per.rows(), per.cols());
        // fmt::print(Mycolors::blue, "{},{}.\n", y.rows(), y.cols());
        // fmt::print(Mycolors::blue, "{},{}.\n", new_y.rows(), new_y.cols());

        matd new_coords(coodinates.rows(), coodinates.cols());
        new_coords << x, new_y;
        return new_coords;
    }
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
    m.def("hicks_henne", &hicks_henne, nb::arg("coordinates"), nb::arg("xk"), nb::arg("heights"), nb::arg("p") = 3, nb::arg("alpha") = 8.0, nb::arg("beta") = 10.0);
    // m.def("add", &add,nb::arg("a"),nb::arg("b")=1,"This function adds two numbers and increments if only one is provided.");
    // m.def("mul",nb::overload_cast<nb::DRef<Eigen::MatrixXf>,int>(&mul),nb::arg("x"),nb::arg("b")=2,"This function mul a numbers to a matrix without copy.");
    // m.def("mul",nb::overload_cast<nb::DRef<Eigen::MatrixXd>,int>(&mul),nb::arg("x"),nb::arg("b")=2,"This function mul a numbers to a matrix without copy.");
}
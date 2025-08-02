#include <pybind11/embed.h>
#include <iostream>

namespace py = pybind11;
using namespace py::literals;

PYBIND11_EMBEDDED_MODULE(fast_calc, m) {
    m.def("add", [](int i, int j) {
        return i + j;
    });
}

int main() {
    py::scoped_interpreter guard{};
    
    // basic: using python API
    py::print("Hello, World!");

    // executing python code
    py::exec(R"(
        kwargs = dict(name="World", number=42)
        message = "Hello, {name}! The answer of {number}".format(**kwargs)
        print(message)
    )");

    // executing python code using pybind11 API
    auto kwargs = py::dict("name"_a="World", "number"_a=42);
    auto message = "Hello, {name}! The answer is {number}"_s.format(**kwargs);
    py::print(message);

    // combined python script and API
    py::exec(R"(
        message = "Hello, {name}! The answer of {number}".format(**kwargs)
    )", py::globals(), kwargs);

    auto py_message = kwargs["message"].cast<std::string>();
    std::cout << py_message << std::endl;

    // import python library
    py::module_ sys = py::module_::import("sys");
    py::print(sys.attr("path"));
    
    // import custom python
    py::module_ calc = py::module_::import("py_lib.calc");
    py::object result = calc.attr("add")(1, 2);
    int n = result.cast<int>();
    assert(n == 3);

    // import embedded pthon
    py::module_ fast_calc = py::module_::import("fast_calc");
    n = fast_calc.attr("add")(1, 2).cast<int>();
    assert(n == 3);

}

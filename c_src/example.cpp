#include <pybind11/pybind11.h>

namespace py = pybind11;

int add(int i = 1, int j = 2) {
	return i + j;
}


PYBIND11_MODULE(example, m) {
	// add attributes
	m.attr("the_answer") = 42;
	py::object world = py::cast("World");
	m.attr("what") = world;
	
	// add functions
	m.doc() = "pybind11 example plugin"; // optional module doctring
    m.def("add1", &add, "a function that adds two number",
		       py::arg("i") = 1, py::arg("j") = 2);	

	using namespace pybind11::literals;
	m.def("add2", &add, "a function that adds two number",
		       "i"_a, "j"_a);	// '_a' suffix forms a c++11 literal which is equivalent to arg

}

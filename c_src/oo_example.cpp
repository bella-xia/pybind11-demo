#include <pybind11/pybind11.h>
#include <pybind11/native_enum.h>
#include <string>


struct Pet {
public:
	Pet(const std::string &name) : name(name), age(0) {}
	void setName(const std::string &name_) { this->name = name_; }
	const std::string &getName() const { return this->name; }
    
    void set(int age_) { this->age = age_; }
    void set(const std::string &name_) { this->name = name_; }

    int age;
private:
	std::string name;
};


struct Dog : Pet {
public:
    Dog(const std::string &name) : Pet(name) {}
    std::string bark() const { return "woof!"; }
    std::string intro;
};


struct Widget {
public:
    int foo(int x, int y) { return x + y; }
    int foo(int x, int y) const { return x - y; }
};


struct PetEnum {
    enum Kind {
        Dog = 0,
        Cat
    };
    
    struct Attributes {
        float age = 0;
    };

    PetEnum(const std::string &name, Kind type) : name(name), type(type) {}

    std::string name;
    Kind type;
    Attributes attr;
};


namespace py = pybind11;


PYBIND11_MODULE(oo_example, m) {
	py::class_<Pet>(m, "Pet")
		.def(py::init<const std::string &>())
		.def("__repr__", 
	        [](const Pet &a) {
		        return "<oo_example.Pet named '" + a.getName() + "'>"; 
		    })
        .def_property("name", &Pet::getName, &Pet::setName)
        .def_readwrite("age", &Pet::age)
        .def("set", static_cast<void (Pet::*)(int)>(&Pet::set), "set pet's age")
        .def("set", static_cast<void (Pet::*)(const std::string &)>(&Pet::set), "set the pet's name");

    py::class_<Dog, Pet /* <- specifies C++ parent type */>(m, "Dog")
        .def(py::init<const std::string &>())
        .def("bark", &Dog::bark)
        .def_readwrite("intro", &Dog::intro);

    py::class_<Widget>(m, "Widget")
        .def(py::init<>())
        .def("foo_mutable", static_cast<int (Widget::*)(int, int)>(&Widget::foo))
        .def("foo_const", static_cast<int (Widget::*)(int, int) const>(&Widget::foo));


    py::class_<PetEnum> petEnum(m, "PetEnum");
    petEnum.def(py::init<const std::string &, PetEnum::Kind>())
           .def_readwrite("name", &PetEnum::name)
           .def_readwrite("type", &PetEnum::type)
           .def_readwrite("attr", &PetEnum::attr);
    
    py::native_enum<PetEnum::Kind>(petEnum, "Kind", "enum.Enum")
        .value("Dog", PetEnum::Kind::Dog)
        .value("Cat", PetEnum::Kind::Cat)
        .export_values()
        .finalize();
    
    py::class_<PetEnum::Attributes>(petEnum, "Attributes") 
        .def(py::init<>())
        .def_readwrite("age", &PetEnum::Attributes::age);
}


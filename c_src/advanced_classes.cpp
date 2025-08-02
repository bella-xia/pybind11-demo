#include <pybind11/pybind11.h>
#include <pybind11/operators.h>
#include <iostream>
#include <string>
#include <vector>

class Animal {
public:
    virtual ~Animal() { }
    virtual std::string go(int n_times) = 0;
    virtual std::string name() { return "unknown"; }
};

class Dog : public Animal {
public:
    std::string go(int n_times) override {
        std::string result;
        for (int i = 0; i < n_times; i++) result += "woof! ";
        return result;
    }
    virtual std::string bark() { return "woof!"; }
};

std::string call_go(Animal *animal) {
    return animal->go(3);
}

class CustomConstructor {
private:
    CustomConstructor(int) {}
public:
    static CustomConstructor create(int a) { return CustomConstructor(a); }
    
    /* other publically callable constructors */
    CustomConstructor(double) {}
    CustomConstructor(int, int) {}
    CustomConstructor(std::string) {}

};

struct Aggregate {
    int a;
    std::string b;
    double c;
};

class Vector2 {
public:
    Vector2(float x, float y): x(x), y(y) {}
    Vector2 operator+(const Vector2 &v) const { return Vector2(x + v.x, y + v.y); }
    Vector2& operator+=(const Vector2 &v) { x += v.x; y += v.y; return *this; }
    Vector2 &operator*=(float v) { x *= v; y *= v; return *this; }
    friend Vector2 operator*(float f, const Vector2 &v) { return Vector2(f * v.x, f * v.y); }
    friend Vector2 operator*(const Vector2 &v, float f) { return Vector2(f * v.x, f * v.y); }
    std::string toString() const { return "[" + std::to_string(x) + ", " + std::to_string(y) + "]"; }
private:
    float x, y;
};


namespace py = pybind11;

template <class AnimalBase = Animal>
class PyAnimal : public AnimalBase, py::trampoline_self_life_support {
public:
    /* inherits the constructors */
    using AnimalBase::AnimalBase;

    /* transpoline (need one for each virtual function) */
    std::string go(int n_times) override {
        PYBIND11_OVERRIDE_PURE( /* use _PURE for pure virtual functions */
            std::string,    /* return type */
            AnimalBase,         /* parent class */
            go,             /* name of function in c++ (must meet python name) */
            n_times         /* argument(s) */
        );
    }
    
    std::string name() override {
        PYBIND11_OVERRIDE( /* for functions that have a default implementation */
            std::string,
            AnimalBase,
            name,
        );
    }
};

template <class DogBase = Dog>
class PyDog : public PyAnimal<DogBase> {
public:
    using PyAnimal<DogBase>::PyAnimal;
 
    std::string go(int n_times) override {
        PYBIND11_OVERRIDE(
            std::string,  
            DogBase,      
            go,         
            n_times    
        );
    }
       std::string bark() override {
        PYBIND11_OVERRIDE(
            std::string,
            DogBase,
            bark,
        );
    }
};

class TensorWrapper {
public:
    std::vector<float> data;
    std::string tag;

    TensorWrapper(size_t size, std::string tag="original") : data(size, 0.0), tag(std::move(tag)) {}

    TensorWrapper(TensorWrapper&& other) : data(std::move(other.data)), tag(std::move(other.tag)) {}

    TensorWrapper shallowcopy() const {
        TensorWrapper copied = TensorWrapper(this->data);
        copied.tag = "shallow-copy-of-" + this->tag;
        return copied;
    }
    TensorWrapper deepcopy(py::dict) const {
        return TensorWrapper(*this);
    }

    void set(size_t idx, float value) { if (idx < data.size()) data[idx] = value; }
    float get(size_t idx) { return (idx < data.size()) ? data[idx] : -1; }

private:
    /* constructors used for copy functions */
    TensorWrapper(const TensorWrapper &other) :  tag("deep-copy-of-" + other.tag) {
        data = std::vector<float>(other.data.size(), 0.0);
        for (int i = 0; i < data.size(); i++) data[i] = other.data[i];
    }
    TensorWrapper(const std::vector<float> &data) : data(data) { }
};

using namespace pybind11::literals;

PYBIND11_MODULE(adv_cls, m) {
    py::class_<Animal, PyAnimal<>, py::smart_holder> animal(m, "Animal");
    py::class_<Dog, Animal, PyDog<>, py::smart_holder> dog(m, "Dog");
    
    animal.def(py::init<>())
          .def("go", &Animal::go)
          .def("name", &Animal::name);

    dog.def(py::init<>())
       .def("bark", &Dog::bark);
    
    m.def("call_go", &call_go);

    py::class_<CustomConstructor>(m, "CustomConstructor")
        .def(py::init(&CustomConstructor::create))
        .def(py::init([](std::string arg) {
            return std::unique_ptr<CustomConstructor>(new CustomConstructor(arg));
        }))
        .def(py::init([](int a, int b) {return new CustomConstructor(a, b); }))
        .def(py::init<double>());

    py::class_<Aggregate>(m, "Aggregate")
        .def(py::init<int, const std::string &, double>())
        .def_readwrite("a", &Aggregate::a)
        .def_readwrite("b", &Aggregate::b)
        .def_readwrite("c", &Aggregate::c);

    py::class_<Vector2>(m, "Vector2")
        .def(py::init<float, float>())
        .def(py::self + py::self)
        .def(py::self += py::self)
        .def(py::self *= float())
        .def(float() * py::self)
        .def(py::self * float())
        .def("__repr__", &Vector2::toString);

    py::class_<TensorWrapper>(m, "TensorWrapper")
        .def(py::init<int, std::string>(), py::arg("size"), py::arg("tag") = "original")
        .def("__copy__", &TensorWrapper::shallowcopy, py::return_value_policy::move)
        .def("__deepcopy__", &TensorWrapper::deepcopy, "memo"_a, py::return_value_policy::move)
        .def("set", &TensorWrapper::set)
        .def("get", &TensorWrapper::get);
}

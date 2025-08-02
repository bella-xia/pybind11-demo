#include <pybind11/pybind11.h>
#include <iostream>
#include <string>


struct DataBuffer {
public:
    struct Data { int meta = 0; };
    DataBuffer(): data(new Data) {}
    Data * get_data() { return this->data; }    
private:
   Data *data;
};

struct Nurse {
public:
    struct Patient { int id = 0; };
    struct NurseMeta {
        int id = 0;
        std::string spec = "anonymous nurse";
    };

    Nurse(struct NurseMeta &meta_): meta(&meta_) {}

    int get_id() const { return this->meta->id; }
    std::string get_spec() const { return this->meta->spec; }
    int get_num_patients() const { return patients.size(); }
    struct Patient *get_patient(int idx) const {
        if (idx >= this->patients.size()) return nullptr;
        return patients[idx];
    }
    
    void append(struct Patient &patient_) {
        patients.push_back(&patient_);
    }
private:
    struct NurseMeta *meta;
    std::vector<struct Patient *> patients;

};

namespace py = pybind11;

struct PyObjectPrinter {
    void print_dict(const py::dict &dict) {
        for (auto item : dict) {
            std::cout << "key=" << std::string(py::str(item.first)) << ", ";
            std::cout << "value=" << std::string(py::str(item.second)) << std::endl;
        }
    }

};

PYBIND11_MODULE(adv_fns, m) {
    py::class_<DataBuffer> m_buf(m, "DataBuffer");

    m_buf.def(py::init<>())
         .def("getDataOwner", &DataBuffer::get_data, py::return_value_policy::take_ownership)
         .def("getDataCopy", &DataBuffer::get_data, py::return_value_policy::copy)
         .def("getDataMove", &DataBuffer::get_data, py::return_value_policy::move)
         .def("getDataRef",  &DataBuffer::get_data, py::return_value_policy::reference);

    py::class_<DataBuffer::Data>(m_buf, "Data")
        .def(py::init<>())
        .def_readwrite("meta", &DataBuffer::Data::meta);

    py::class_<Nurse> m_nurse(m, "Nurse");

    m_nurse.def(py::init<Nurse::NurseMeta &>(), py::keep_alive<1, 2>())
           .def("get_id", &Nurse::get_id)
           .def("get_spec", &Nurse::get_spec)
           .def("append", &Nurse::append, py::keep_alive<1, 2>())
           .def("get_patient", &Nurse::get_patient, py::keep_alive<1, 0>())
           .def("get_num_patients", &Nurse::get_num_patients);

    py::class_<Nurse::NurseMeta>(m_nurse, "NurseMeta")
        .def(py::init<>())
        .def_readwrite("id", &Nurse::NurseMeta::id)
        .def_readwrite("spec", &Nurse::NurseMeta::spec);

    py::class_<Nurse::Patient>(m_nurse, "Patient")
        .def(py::init<>())
        .def_readwrite("id", &Nurse::Patient::id);
    
    py::class_<PyObjectPrinter>(m, "PyObjectPrinter")
        .def(py::init<>())
        .def("print_dict", &PyObjectPrinter::print_dict);
}

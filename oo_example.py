from c_lib import oo_example
from enum import Enum

if __name__ == '__main__':
    print('===> testing class Pet:')
    p = oo_example.Pet('Molly')
    print('\n===> check variable instance P:')
    print(p, p.name, p.age)

    print('\n===> check setName and getName functions:')
    print('the current name is:', p.name)
    p.name = 'Charly'
    print('modified name as:', p.name)

    print('\n===> checking overloaded setter function')
    p.set('Sue')
    print('setter modifies name to', p.name)
    p.set(3)
    print('setter modifies age to', p.age)

    print('\n===> testing subclass Dog:')
    d = oo_example.Dog('Doggy')
    d.intro = "hi i am a dog, my name is _";
    print(d.intro, d.name)
    print(d.bark())
    
    w = oo_example.Widget()
    print('\n===> checking overloaded function with difference in mutability')
    print('mutable function: 1+2 =', w.foo_mutable(1, 2))
    print('const function: 1-2 =', w.foo_const(1, 2))
    
    print('\n===>checking complex pet classes with embedded struct and enum')
    kind_enum = oo_example.PetEnum.Kind
    pe = oo_example.PetEnum("proxy", kind_enum(0))
    print('pe:', pe)
    print('pe.name:', pe.name)
    print('pe.type:', pe.type)
    print('pe.attr:', pe.attr)
    print('pe.attr.age:', pe.attr.age)

    pe.name = 'non-proxy'
    print('modified pe.name to:', pe.name)
    pe.type = kind_enum(1)
    print('modified pe.type to:', pe.type)
    pe.attr.age = 3
    print('modified pe.attr.age to:', pe.attr.age)

from c_lib import adv_cls
import copy

class Cat(adv_cls.Animal):
    def __init__(self, name):
        adv_cls.Animal.__init__(self)
        self.name_ = name
    
    def go(self, n_times):
        return "meow!" * n_times

    def name(self):
        return self.name_

class Dachshund(adv_cls.Dog):
    
    def __init__(self, name):
        adv_cls.Dog.__init__(self)
        self.name_ = name

    def name(self):
        return self.name_

    def bark(self):
        return "yap!"

if __name__ == '__main__':
    
    print('===> test basic overriding virtual functions in python')
    d = adv_cls.Dog()
    print('calling dog go:', adv_cls.call_go(d))
    c = Cat('lulu')
    print('calling cat go:', c.name(), 'says', adv_cls.call_go(c))
    
    ds = Dachshund('puppy')
    print('calling dachshund go:', ds.name(), 'says', adv_cls.call_go(ds))
    print('dachshund bark:', ds.bark())

    print('\n===> test custom constructors')
    inst1 = adv_cls.CustomConstructor(1) # int
    inst2 = adv_cls.CustomConstructor(1, 2) # (int, int)
    inst3 = adv_cls.CustomConstructor('hello world') # string
    inst4 = adv_cls.CustomConstructor(1.02) # double

    print('\n===> test brace initialization')
    aggre = adv_cls.Aggregate(1, 'hello world!', 3.1415926)
    print('initialized Aggregate instance with arguments:', aggre.a, ",", aggre.b,",", aggre.c)

    print('\n===> test operator overload') 
    vec1 = adv_cls.Vector2(0.1, 0.2)
    vec2 = adv_cls.Vector2(3.8, 8.3)
    print('initialized vector2:', vec1)
    print('initialized vector2:', vec2)

    vec3 = vec1 + vec2
    print('+ operation on two vectors:', vec3)
    vec1 += vec2
    print('+= operation on two vectors:', vec1)

    vec2 *= 3
    print('*= operation on two vectors:', vec2)
    vec4 = vec1 * 5
    vec5 = 5 * vec3
    print('* operation on both directions:', vec4, vec5)
   
    print('\n===> test shallow and deep copy on classes')
    t_ori = adv_cls.TensorWrapper(10)
    print('initialized original instace, idx 0 has value:', t_ori.get(0))
    t_shallow = copy.copy(t_ori)
    t_deep = copy.deepcopy(t_ori)
    print('shallow copy instance, idx 0 has value:', t_shallow.get(0))
    print('deep copy instance, idx 0 has value:', t_deep.get(0))
    t_ori.set(0, 3.1415)
    print('initialized original instace, idx 0 has value:', t_ori.get(0))
    print('shallow copy instance, idx 0 has value:', t_shallow.get(0))
    print('deep copy instance, idx 0 has value:', t_deep.get(0))

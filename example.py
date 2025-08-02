from c_lib import example

if __name__ == '__main__':
    print('attribute "the answer"=', example.the_answer)
    print('attribute "what"=', example.what)
    res1 = example.add1()
    res2 = example.add2(i=4, j=5)
    print(res1, res2)

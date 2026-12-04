#include <iostream>
#include <cassert>
#include "stack.hpp"
using namespace std;

int main(){
    AStack<int> s;
    assert(s.isEmpty() == true);
    
    s.push(10); s.push(20); s.push(30);
    
    assert(s.isEmpty() == false);
    assert(s.peek() == 30);
    assert(s.pop() == 30);
    assert(s.peek() == 20);

    AStack<int> s2 = s; 
    assert(s2.pop() == 20);
    assert(s.peek() == 20);

    AStack<int> s3 = std::move(s);
    assert(s3.pop() == 20);

    bool caught = false;
    try {
        s3.pop(); s3.pop(); 
    } catch (const errors& e) {
        caught = true;
    }
    assert(caught);

    LStack<string> s0;
    
    assert(s0.isEmpty() == true);
    
    s0.push("key");
    s0.push("lambda");
    s0.push("week");
    
    assert(s0.peek() == "week");
    assert(s0.pop() == "week");
    assert(s0.peek() == "lambda");

    LStack<string> s2l = s0; 
    assert(s2l.pop() == "lambda"); 
    assert(s2l.peek() == "key");

    LStack<string> s3l = std::move(s0);
    assert(s3l.pop() == "lambda");
    assert(s3l.pop() == "key");

    Limitedstack<int, AStack> ls(3); 
    ls.push(1); ls.push(2); ls.push(3);

    caught = false;
    try {
        ls.push(4);
    } catch (const errors& e) {
        caught = true;
    }
    assert(caught);

    assert(ls.peek() == 3);
    ls.pop(); ls.push(4); 
    assert(ls.peek() == 4);

    cout << "All tests've been passed." << endl;
    return 0;
}

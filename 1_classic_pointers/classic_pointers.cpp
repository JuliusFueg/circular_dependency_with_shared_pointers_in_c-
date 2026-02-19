/* 
Pointers:
- variables which store the address of another variable
- pointer variables have no inherent mechanism to clean up after themselves ("dumb pointers")
- problems for example: memory leaks when simply not deleting the pointer or when the function returns early, ...
*/

#include <iostream>

/*
// Example 1: not deleting pointer
int main()
{
    int* ptr = new int;

    delete ptr;

    _CrtDumpMemoryLeaks();

    return 0;
}
*/

// Example 2: function returns early
int main()
{
    int* ptr = new int;

    int x;
    std::cout << "Enter an integer: ";
    std::cin >> x;

    if (x == 0) {
        std::cout << "The function returns early and ptr wasn't be deleted!" << std::endl;
        
        _CrtDumpMemoryLeaks();
        
        return 1;
    }

    // do stuff with ptr here

    delete ptr;
    std::cout << "ptr was deleted!" << std::endl;

    _CrtDumpMemoryLeaks();

    return 0;
}
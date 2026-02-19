/* 
Smart pointers:
- classes that manage dynamically allocated memory and ensure that memory gets deleted when the smart pointer object goes out of scope
- three smart pointer classes: 
    - std::unique_pointer
    - std::shared_pointer
    - std::weak_pointer
- deprecated smart pointer class: std::auto_pointer
- smart pointer classes reside in <memory>
- std::unique_pointer: 
    - manages a single non-shareable resource
    - one object ownership per pointer
    - disables copy semantics, requires move semantics
*/

#include <iostream>
#include <memory> // for std::unique_ptr

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

int main()
{
    // allocate a Resource object and have it owned by std::unique_ptr
    std::unique_ptr<Resource> res{ new Resource() };

    return 0;
} // res goes out of scope here, and the allocated Resource is destroyed
// can't use _CrtDumpMemoryLeaks(); to check for memory leaks here because I can't check memory after res is destroyed
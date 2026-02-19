/* 
std::shared_pointer: 
    - designed for multiple smart pointers co-owning the same resource
    - keeps track of how many std::shared_ptr are sharing the resource
    - resource will not be destroyed until the last std::shared_ptr managing it is destroyed
    - copy semantics should be used to create additional std::shared_ptr pointing to the same object
*/

#include <iostream>
#include <memory> // for std::shared_ptr

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

/*
// Example 1: create another std::shared_ptr pointing to the same object with copy constructor
int main()
{
    Resource* res{ new Resource }; // allocate a Resource object

    std::shared_ptr<Resource> ptr1{ res }; // give ownership to std::shared_ptr with copy constructor
    {
        std::cout << "ptr1 aquired " << std::endl;
        std::cout << "ptr1.use_count: " << ptr1.use_count() << std::endl;

        std::shared_ptr<Resource> ptr2{ ptr1 }; // make another std::shared_ptr pointing to the same object with copy constructor

        std::cout << "ptr2 aquired " << std::endl;
        std::cout << "ptr1.use_count: " << ptr1.use_count() << std::endl;
        std::cout << "ptr2.use_count: " << ptr2.use_count() << std::endl;
        std::cout << "ptr2 destroyed" << std::endl;
    } // ptr2 goes out of scope here, but res is not yet destroyed

    std::cout << "ptr1.use_count: " << ptr1.use_count() << std::endl;
    std::cout << "ptr1 destroyed" << std::endl;

    return 0;
} // ptr1 goes out of scope here, and the allocated Resource is destroyed
*/

// Example 2: create ptr2 directly from res (instead of ptr1)
int main()
{
    Resource* res = new Resource; // allocate a Resource object

    std::shared_ptr<Resource> ptr1{ res }; // give ownership to std::shared_ptr with copy constructor
    {
        std::cout << "ptr1 aquired " << std::endl;
        std::cout << "ptr1.use_count: " << ptr1.use_count() << std::endl;

        std::shared_ptr<Resource> ptr2{ res }; // create ptr2 directly from res (instead of ptr1)

        // now the two pointers individually count the existing ownerships to the Resource object 

        std::cout << "ptr2 aquired " << std::endl;
        std::cout << "ptr1.use_count: " << ptr1.use_count() << std::endl;
        std::cout << "ptr2.use_count: " << ptr2.use_count() << std::endl;
        std::cout << "ptr2 destroyed" << std::endl;
    } // ptr2 goes out of scope here, and the allocated Resource is destroyed!

    std::cout << "ptr1.use_count: " << ptr1.use_count() << std::endl; // ptr1 still thinks that the Resource object exists
    std::cout << "ptr1 destroyed" << std::endl;

    return 0;
} // ptr1 goes out of scope here, and the allocated Resource is destroyed again

// -> "smart pointers are suddenly not so smart anymore" :)
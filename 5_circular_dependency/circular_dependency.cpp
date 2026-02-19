/* 
Circular dependency issues with std::shared_pointers:
- a series of references where each object references the next object 
  and the last object references back to the first -> causing a referential loop
- no objects in the series can be deallocated because they all think some other object still needs it
- each object ends up keeping the next object alive
- std::make_shared() should be used to create a std::shared_pointer
- example with one and two objects but possible with unlimited amount of objects
*/

#include <iostream>
#include <memory> // for std::shared_ptr
#include <string>

/*
// Example 1: Two objects creating a circular dependency
class Person
{
    std::string m_name;
    std::shared_ptr<Person> m_partner; // initially created empty

public:

    Person(const std::string& name) : m_name(name)
    {
        std::cout << m_name << " created\n";
    }
    ~Person()
    {
        std::cout << m_name << " destroyed\n";
    }

    friend bool partnerUp(std::shared_ptr<Person>& p1, std::shared_ptr<Person>& p2)
    {
        if (!p1 || !p2)
            return false;

        p1->m_partner = p2;
        p2->m_partner = p1;

        std::cout << p1->m_name << " is now partnered with " << p2->m_name << '\n';

        return true;
    }
};

int main()
{
    auto lucy{ std::make_shared<Person>("Lucy") }; // create a Person named "Lucy"
    auto ricky{ std::make_shared<Person>("Ricky") }; // create a Person named "Ricky"

    std::cout << "lucy.use_count: " << lucy.use_count() << std::endl;
    std::cout << "ricky.use_count: " << ricky.use_count() << std::endl;
    partnerUp(lucy, ricky); // Make "Lucy" point to "Ricky" and vice-versa
    std::cout << "lucy.use_count: " << lucy.use_count() << std::endl;
    std::cout << "ricky.use_count: " << ricky.use_count() << std::endl;

    // freeing one Lucy count and one Ricky count, but there is still one count each left

    std::cout << "No deallocations took place!" << std::endl;

    return 0;
}// “Lucy” ends up keeping “Ricky” from being destroyed, and “Ricky” ends up keeping “Lucy” from being destroyed.
*/

// Example 2: reductive case with a single object
class Resource
{
public:
    std::shared_ptr<Resource> m_ptr {}; // initially created empty

    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

int main()
{
    auto ptr1 { std::make_shared<Resource>() };

    std::cout << "ptr1.use_count: " << ptr1.use_count() << std::endl;
    ptr1->m_ptr = ptr1; // m_ptr is now sharing the Resource that contains it
    std::cout << "ptr1 sharing resource with itself " << std::endl;
    std::cout << "ptr1.use_count: " << ptr1.use_count() << std::endl;

    return 0;
} // can't set m_ptr to something else because we don't have ptr1 anymore -> memory leak

// -> "smart pointers are suddenly not so smart anymore" :)
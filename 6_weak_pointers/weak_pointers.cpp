/*
std::weak_pointer:
- std::weak_ptr was designed to solve the “circular dependency” problem
- smart pointer that can see and use a shared resource, but does not participate in the ownership of that resource
    -> std::weak_pointer does not increase count of object references
- std::shared_pointers only check the count of the std::shared_pointers when trying to deallocate memory
- are not directly usable (they have no operator->), must first convert it into a std::shared_ptr (use the lock() member function)
*/

#include <iostream>
#include <memory> // for std::shared_ptr and std::weak_ptr
#include <string>

/*
// Example 1: Solve circular dependency issue with std::weak_pointer
class Person
{
    std::string m_name;
    std::weak_ptr<Person> m_partner; // note: This is now a std::weak_ptr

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
    auto lucy{ std::make_shared<Person>("Lucy") };
    auto ricky{ std::make_shared<Person>("Ricky") };

    std::cout << "lucy.use_count: " << lucy.use_count() << std::endl;
    std::cout << "ricky.use_count: " << ricky.use_count() << std::endl;
    partnerUp(lucy, ricky);
    std::cout << "lucy.use_count: " << lucy.use_count() << std::endl;
    std::cout << "ricky.use_count: " << ricky.use_count() << std::endl;

    return 0;
}
*/

// Example 2: 
class Person
{
    std::string m_name;
    std::weak_ptr<Person> m_partner; // note: This is now a std::weak_ptr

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

    const std::shared_ptr<Person> getPartner() const { return m_partner.lock(); } // use lock() to convert weak_ptr to shared_ptr
    const std::string& getName() const { return m_name; }
};

int main()
{
    auto lucy{ std::make_shared<Person>("Lucy") };
    auto ricky{ std::make_shared<Person>("Ricky") };

    std::cout << "lucy.use_count: " << lucy.use_count() << std::endl;
    std::cout << "ricky.use_count: " << ricky.use_count() << std::endl;
    partnerUp(lucy, ricky);
    std::cout << "lucy.use_count: " << lucy.use_count() << std::endl;
    std::cout << "ricky.use_count: " << ricky.use_count() << std::endl;

    auto partner = ricky->getPartner(); // get shared_ptr to Ricky's partner
    std::cout << ricky->getName() << "'s partner is: " << partner->getName() << '\n';

    std::cout << "lucy.use_count: " << lucy.use_count() << std::endl;
    std::cout << "ricky.use_count: " << ricky.use_count() << std::endl;

    return 0;
}

/*
// Example 3: Avoiding dangling pointers with std::weak_ptr
class Resource
{
public:
    Resource() { std::cerr << "Resource acquired\n"; }
    ~Resource() { std::cerr << "Resource destroyed\n"; }
};

// Returns a dumb pointer to an invalid object
Resource* getDumbPtr()
{
    auto ptr{ std::make_unique<Resource>() };
    return ptr.get();
} // ptr goes out of scope, Resource destroyed

// Returns a std::weak_ptr to an invalid object
std::weak_ptr<Resource> getWeakPtr()
{
    auto ptr{ std::make_shared<Resource>() };
    return std::weak_ptr<Resource>{ ptr };
} // ptr goes out of scope, Resource destroyed

int main()
{
    auto dumb{ getDumbPtr() };
    std::cout << "Our dumb ptr is: " << ((dumb == nullptr) ? "nullptr\n" : "non-null\n");

    auto weak{ getWeakPtr() };
    std::cout << "Our weak ptr is: " << ((weak.expired()) ? "expired\n" : "valid\n");

    return 0;
}
*/
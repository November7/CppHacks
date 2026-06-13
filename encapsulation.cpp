#include <cstdint>
#include <cstring>
#include <iostream>

class Encapsulation 
{
private:
    int data;
public:
    int getData() const { return data; }
    void setData(int value) { data = value; }
};

// Structure with the same layout (if there were more fields, they would need to be accounted for)
struct Hack 
{ 
    int data; 
};

union HackUnion 
{
    Encapsulation object; // Encapsulation object
    int pureData; // Encapsulation has only one field, so this demo can treat it as raw data
};

int main() 
{
    Encapsulation   obj;                   // Encapsulation object
    int             hackValue   = 0;       // A variable outside Encapsulation, used for the stack-layout demo
    HackUnion       hackUnion;             // Use a union to bypass encapsulation
    Hack           *hackPtr1    = nullptr; // Reinterpret the object's memory as a matching struct
    int            *hackPtr2    = nullptr; // Reinterpret the object's memory as int
    int            *hackPtr3    = nullptr; // Pointer arithmetic based on stack layout
    unsigned char  *hackBytes   = nullptr; // Access the object's bytes directly
    std::intptr_t   objAddress  = 0;
    std::intptr_t   hackValueAddress = 0;
    std::intptr_t   byteOffset   = 0;
    int             hackRead     = 0;
    int             hackValue4   = 0;
    int             hackValue5   = 0;

    // Legitimate use of the Encapsulation API
    obj.setData(10);
    std::cout << "Legal write: " << obj.getData() << "\n";

    // 1. Use a union to bypass encapsulation - direct access to the private field through the union member
    hackUnion.object = obj; // Set the value through the class API, then read it through the union member    
    hackUnion.pureData = 20;
    obj = hackUnion.object; // Assign it back to the class object after modifying the union member
    std::cout << "HackUnion write: " << obj.getData() << "\n";

    // 2. Illegal, but possible in this demo - access the private field through a pointer cast to a matching layout
    hackPtr1 = reinterpret_cast<Hack*>(&obj);    
    hackPtr1->data = 30;
    std::cout << "Hackptr1 write: " << obj.getData() << "\n";

    // 3. Another illegal, but working demo - access the private field through a pointer cast directly to int
    hackPtr2 = reinterpret_cast<int*>(&obj); // Raw memory reinterpretation as int    
    *hackPtr2 = 40; // Change the value directly through the pointer, bypassing the class methods
    std::cout << "HackPtr2 write: " << obj.getData() << "\n";

    // 4. Stack-layout demo: this relies on raw address arithmetic and is undefined behavior in real code
    hackPtr3 = &hackValue;
    objAddress = reinterpret_cast<std::intptr_t>(&obj);
    hackValueAddress = reinterpret_cast<std::intptr_t>(&hackValue);
    byteOffset = objAddress - hackValueAddress;
    hackPtr3 += byteOffset / static_cast<std::intptr_t>(sizeof(int)); // Move the pointer by the computed number of ints
    
    *hackPtr3 = 50;
    std::cout << "HackPtr3 write: " << obj.getData() << "\n";

    // 5. Access the object's byte representation and write through a raw buffer
    hackValue4 = 60;
    hackBytes = reinterpret_cast<unsigned char*>(&obj);
    std::memcpy(&hackRead, hackBytes, sizeof(hackRead));
    std::memcpy(hackBytes, &hackValue4, sizeof(hackValue4));
    std::cout << "HackBytes write: " << obj.getData() << "\n";

    hackValue5 = 70;
    // 6. Overwrite the entire object representation with memcpy
    std::memcpy(&obj, &hackValue5, sizeof(hackValue5));
    std::cout << "Memcpy write: " << obj.getData() << "\n";

    return 0;
}

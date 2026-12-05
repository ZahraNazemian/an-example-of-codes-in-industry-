
#include <iostream>
#include <string>
class Package{
    std::string packageID;
    std::string customerName;
    std::string destination;
    double weight;
public:
    static int totalPackage;
    Package(std::string packageID = "N/A",
            std::string customerName = "unknown",
            std::string destination = "unknown",
          double  weight =0.0)
    {
       this-> packageID =  packageID;
        this-> customerName = customerName;
        this->  destination = destination;
        this->  weight =weight;
        totalPackage++;
    }
    void display () const
    {
        std::cout<< " packageID: " << packageID << std::endl;
        std::cout<< " customerName: " << customerName << std::endl;
        std::cout<< " destination: " << destination << std::endl;
        std::cout<< " weight: kg " << weight << std::endl;
        
    }
    double getWeight(){
        return weight;
    }
    ~Package() {
        std::cout<< " package object destroyed! with ID:" << packageID  << std::endl;
    }
};
int Package::totalPackage = 0;

// Class Employee
class Employee{
protected:
    int empID;
    std::string name;
public:
    Employee ( int id=0, std::string n = "Unknown" ){
        empID =id;
        name = n;
    }
    
    void displayEmployee() const
    {
        std::cout<< " empID: " << empID << std::endl;
        std::cout<< " name: " << name << std::endl;
    }
    virtual void work () {
        std::cout << name << "Is doing general company work" << std::endl;
    }
    virtual ~Employee(){}
};
// Derived class:
class Driver: public Employee{
    int LicenceNumber;
public:
    Driver ( int id, std::string n, int m ): Employee(id, n){
        LicenceNumber = m;
    }
    void work() override{
        std::cout << name << "Is driving here!" << std::endl;
    }
};

class Shipment{
private:
    std::string shipmentID;
    int packageCount;
    double Totalweight;
    double DeliveryCost;
public:
    Shipment (std::string shipmentID = "S-000",
              int packageCount = 0,
              double Totalweight = 0.0,
              double DeliveryCost =0.0
              ){
        this-> shipmentID =  shipmentID;
        this-> packageCount = packageCount;
        this-> Totalweight= Totalweight;
        this-> DeliveryCost= DeliveryCost;
    }
    void displayShipment() const{
        std::cout << "Informations:" << std::endl;
        std::cout << shipmentID << std::endl;
        std::cout << packageCount << std::endl;
        std::cout << Totalweight << std::endl;
        std::cout << DeliveryCost << std::endl;
    }
    friend class WarehauseManager;
};

class WarehauseManager: public Employee{
public:
    WarehauseManager (int id, std::string n):
    Employee (id, n) {}
     void work () override {
        std::cout << name << "Is managing" << std::endl;
    }
    void inspectShipment(Shipment s)
    {
        std::cout <<  "Manager report:" << std::endl;
        std::cout <<  s.shipmentID << std::endl;
        std::cout <<  s.packageCount << std::endl;
        std::cout <<  s.Totalweight << std::endl;
        std::cout <<  s.DeliveryCost << std::endl;
    }
};
// Stock class
class WarehauseStock{
private:
    std::string itemName;
    int quantity;
    double totalWeight;
public:
    WarehauseStock (std::string item= "",
                    int q= 0, double w=0){
       itemName= item;
    quantity= q;
       totalWeight = w;
    }
    void display () const
    {
       std::cout<<  itemName <<
        quantity <<
        totalWeight << std::endl;
        
    }
    // Operator  ==
    bool operator == (
            const WarehauseStock &other
                      )const {
        return (
                other.itemName == itemName &&
                other.quantity == quantity &&
                other.totalWeight == totalWeight
                );
    }
    // operator ++
    void operator ++ ()
    {
        ++quantity ;
        totalWeight += 10;
    }
};

int main() {
    std::cout << " =====swiftMove Logistics System ====" << std::endl;
    // Pacage object
    Package p1 ( "P102", "Ali", "Lahore", 12.5 );
    Package p2 ( "P103", "sara", "Krachi", 8 );
    std::cout << " package information:" << std::endl;
    p1.display();
    p2.display();
    // constant data memebrs
    std::cout << " Total number of packages:" << Package::totalPackage << std::endl;
    // Array of objects
    std::cout << " =====Array of objects ====" << std::endl;
    Package packageList[2] =
    { Package  ( "P104", "Zahra", "Graz", 80 ),
        p2};
    for (int i= 0; i< 2; i++)
    {
        packageList[i].display();
        std::cout << std::endl;
    }
    //3. Shipment
    Shipment s1 ("S-500", 2, p1.getWeight() + p2.getWeight());
    s1.displayShipment();
    
    //3. Inheritance and polymorphism, WarehauseManager and Driver are children of Employee
    Employee * emp;
    Driver d1(1, "David", 1234);
    WarehauseManager wm1 (2, "Freshte");
    emp = &wm1;
    emp->work();
    emp = &d1;
    emp->work();
    //4.friedn calss
    wm1.inspectShipment(s1);
    // operator overloading
    WarehauseStock SectionA ("Electronics", 10, 100);
    WarehauseStock SectionB ("Electronics", 5, 50);
    WarehauseStock SectionC ("Cloths", 8, 40);
    SectionA.display();
    SectionB.display();
    ++SectionA;
    SectionA.display();
    if (SectionA == SectionB )
        std::cout << "They are equal" << std::endl;
    else std::cout << "They are not equal" << std::endl;
    return 0;
}

## Daily LLD Assignment 01

### 20–30 minutes Beginner

### Part 1: Concept recall
Q1. Explain the difference between Aggregation and Composition.

Use the concept of object lifecycle in your explanation.

Q2. Why is depending on an abstract Payment class better than directly depending on Razorpay?

### Part 2: Identify relationships
Consider an online shopping application.

Identify the relationship in each situation:
1. A Customer places Orders. Both exist independently.
2. A Shopping Cart contains CartItems. CartItems belong exclusively to that cart.
3. A Dog inherits from Animal.
4. An Order calls an EmailService to send a confirmation email.
5. PayPal implements the Payment abstract class.
For each, explain WHY you selected that relationship.

### Part 3: C++ design exercise
We are building a payment system.

Requirements:
- We have an abstract class Payment.
- It has a pure virtual function pay().
- Razorpay and PayPal implement Payment.
- Order should be able to use either payment provider.
- Adding another provider should not require modifying Order's internal logic.
Your tasks:
1. Write the Payment abstract class.
2. Implement Razorpay and PayPal.
3. Design the Order class.
4. Explain how runtime polymorphism helps here.

### Part 4: Design reasoning
Suppose someone creates this class:

            class Employee {
            public:
              void calculateSalary();
              void calculateBonus()
              void saveToDatabase();
              void sendEmail();
              void generatePayslip();
           };

Answer:
1. Does this follow SRP?
2. Which methods should remain together?
3. Which responsibilities should move into separate classes?
4. What problems could occur if we keep everything inside Employee?


## Solution

1. Both represents a HAS-A relationship, but the important difference is ownership and the object lifecycle.

### Aggregation
-Weak Ownership
-Child can exist independently of the parent
-Deleting the parent does not necessarily delete the child
-Hollow Diamond in UML

### Composition
-Strong ownership 
-Cild's lifecycle is controlled by the parent
-Deleting the parent noemally destroys its owned childre
-Filled diamond in UML

#### Example of Aggregaition : Department and Professor
 A Professor can continue to exist even if the department is closed.
#### Example of Composition: House and Rooms
 Rooms Belonging exclusively to that house are destroyed when the house is destroyed.

 # 

2. If order directly depends on RazorPay, the changing to PayPal may require modifying the Order class.
Instead, Order should depends on the abstract Payment class.

            Payment 
            /    \
        RazorPay   PayPal

     Order---> Payment

### Benefits:

- Low coupling: Order does not need to know the internal implementation of a payment provider.
- Extensibility: We can add Stripe or another provider without changing Order's payment logic.
- Testability: We can create a mock payment provider for testing.
- Dependency Inversion Principle: High-level business logic depends on an abstraction rather than a concrete implementation.
The main idea is that Order cares that payment can happen, not how it happens.


## Part 2: Identify relationships

| Situation | Relationship | Why? |
|---|---|---|
| Customer places Orders | Association | Both objects exist independently. One interacts with the other. |
| Shopping Cart contains CartItems | Composition | CartItems belong exclusively to that cart and their lifecycle depends on it. |
| Dog inherits from Animal | Inheritance | Dog is a specialized type of Animal. |
| Order calls EmailService | Dependency | Order uses EmailService to perform an operation. |
| PayPal implements Payment | Inheritance / Realization | PayPal provides the implementation of the abstract payment contract. |

At compile time, Order only knows that payment is of type Payment.

At runtime, C++ determines which overridden pay() function to execute based on the actual object.
Conceptual runtime selection, not a formal UML diagram.
If tomorrow we add a Stripe class:

``` cpp
     class Stripe : public Payment {
    public:
    void pay() override {
        cout << "Payment through Stripe" << endl;
    }
    };
  ```  


We can use it directly:
Stripe stripe;
Order order(stripe);
order.checkout();


We did not modify the Order class.

This also demonstrates the Open/Closed Principle: the system is open for extension but closed for modification.

One assumption in this design is that the provider is selected when constructing the Order. Changing providers afterward would require a different design.

## Part 4: Design reasoning

### Q1. Does this follow SRP?

No, this class violates the Single Responsibility Principle (SRP).

SRP states that a class should have only one reason to change.

The `Employee` class has multiple responsibilities:

- Salary and bonus calculation.
- Database operations.
- Sending emails.
- Generating payslips.

### Q2. Which methods should remain together?

The following methods can remain together:

```cpp
void calculateSalary();
void calculateBonus();
```

Both are related to employee compensation and can be placed inside a `SalaryCalculator` class, assuming they change for the same business reason.

### Q3. Which responsibilities should move into separate classes?

| Class | Responsibility |
|---|---|
| Employee | Store employee information |
| SalaryCalculator | Calculate salary and bonus |
| EmployeeRepository | Handle database operations |
| EmailService | Send emails |
| PayslipGenerator | Generate payslips |

#### Improved class design

```cpp
class Employee {
private:
    int employeeId;
    string name;
};

class SalaryCalculator {
public:
    void calculateSalary();
    void calculateBonus();
};

class EmployeeRepository {
public:
    void saveToDatabase();
};

class EmailService {
public:
    void sendEmail();
};

class PayslipGenerator {
public:
    void generatePayslip();
};
```

### Q4. What problems could occur if we keep everything inside Employee?

- **High Coupling:** Employee becomes dependent on database and email services.
- **Poor Maintainability:** Changing one responsibility requires modifying the Employee class.
- **Difficult Testing:** Testing salary calculation may become dependent on unrelated functionality.
- **Poor Reusability:** Email and database functionality cannot easily be reused by other classes.
- **Multiple Reasons to Change:** Changes in salary rules, database technology, email services or payslip format affect the same class.
- **Higher Risk of Bugs:** Modifying one responsibility may accidentally affect another.

### Conclusion

Separating responsibilities helps achieve:

- Low coupling
- High cohesion
- Better maintainability
- Better testability
- Better reusability

However, creating more classes does not automatically mean better design. Responsibilities should be separated when they have genuinely independent reasons to change.


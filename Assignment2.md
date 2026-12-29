## Daily LLD Assignment 02
#### 20–25 minutes 

### Today's focus: Class relationships + Coupling and Cohesion + SRP

##### We are not jumping into UML yet. First, let's make sure the concepts actually stick.

1. Quick recall (3 min)

Consider these two designs:
- Library contains Books, and books can exist independently of the library.
- House contains Rooms, and rooms are treated as parts of that house.
Question: What is the relationship in each case? Explain the difference using object lifecycles.

2. Design scenario (7 min)
You're designing an online food delivery system.

It contains these classes:
- Customer
- Order
- Restaurant
- Payment
- NotificationService
Identify the relationship between:
1. Customer and Order.
2. Order and Restaurant.
3. Order and Payment.
4. Order and NotificationService.
For each, explain why you chose that relationship. Don't just name it.

3. C++ design task (10 min)
Consider this class:
```cpp
class Order {
public:
    void calculateTotal();
    void saveToDatabase();
    void processPayment();
    void sendConfirmationEmail();
    void printInvoice();
};
```


Your tasks:
1. Does this class follow SRP? Why?
2. Identify which responsibilities should be separated.
3. Suggest the classes that should handle those responsibilities.
4. Write the revised class structure in C++. You don't need to implement every method.
5. Think like a designer (5 min)
Suppose the company decides to replace email notifications with SMS notifications.

Which part of your design should change, and which part should ideally remain unchanged?

Explain your reasoning. Think about coupling, not just the number of classes.

## SOLUTION

1. - The relationship between the library and books is Aggregation because library as a whole contains the books but both of them can exists independently none of them are not depending on each other in any way. 
- There is a whole-part relationship with independent lifecycles.

 - The relatioship between House and the Rooms is composition because both the rooms and the house are depending on each other if one destroyes it going to affect the other as well.

2. ## Q2. Identify Relationships

| Situation | Relationship | Why? |
|---|---|---|
| Customer - Order | Association | - Customer creates an Order.<br>- Order is associated with Customer.<br>- Both have independent lifecycles in our model. |
| Order - Restaurant | Association | - Both can exist independently.<br>- A Restaurant exists without an Order.<br>- An Order can remain in the system even if the Restaurant closes. |
| Order - Payment | Association | - Both can exist independently.<br>- An Order can exist before payment.<br>- A Payment record can also exist independently for accounting purposes. |
| Order - NotificationService | Association | - Orders can exist without the NotificationService.<br>- The NotificationService can serve multiple Orders. |

3. 
#### 1. Does this class follow SRP? Why?
- No it doesn't follow SRP because:
| Method | Reason to Change |
| --- | --- |
| claculateTotal() | Order calculation rules change |
| saveToDatabase() | Database techonoly changes |
| processPayment() | Payment processing rules change |
| sendConfirmationEmail() | Notification requirements change |
| printInvoice() | Invoice format changes |
 
#### 2. Identify which responsibilities should be separated.
| Responsibility	| Suggested class |
| --- | --- |
| Manage order data and calculations |	Order |
| Database operations | OrderRepository | 
| Payment processing | Payment | 
| Sending notifications | NotificationService | 
| Invoice generation | InvoiceService | 

#### 3. Suggest the classes that should handle those responsibilities.
| Responsibility | Suggested class |
| --- | --- |
| Manage order data and calculations |	Order |
| Database operations | OrderRepository | 
| Payment processing | Payment | 
| Sending notifications | NotificationService | 
| Invoice generation | InvoiceService | 

 #### Q4. Test your understanding of coupling
Suppose your application currently sends email notifications, but tomorrow the company wants SMS notifications instead.

Think about these three questions:
1. Which class should change?
2. Which classes should remain unaffected?
3. How can we design the system so that adding SMS notifications requires minimal changes to existing code?
Hint: Remember our Payment abstract class and PayPal example.

- NotificationService will get the method for sending notification when we make the class abstract and create other child class inheriting the pure virtual function of notification class and the method will force the child class method to override the sms class.
- Every other class will remain unaffected.
- We will create Notification abstract class and a pure virtual function and create other child class inheriting the pure virtual function of notification class and the method will force the child class method to override the sms class.


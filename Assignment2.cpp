#include <iostream>
using namespace std;

class NotificationService {
public:
    virtual void send() = 0;
    virtual ~NotificationService() = default;
};

class EmailNotify : public NotificationService {
    public:
    void send() override {
        cout<< "Email Notification sent" << endl;
    }
};

class SMSNotify : public NotificationService {
    public:
    void send() override {
        cout<< "SMS Notification sent" << endl;
    }
};

class Order {
    private: 
    NotificationService& notification;

public:
    Order(NotificationService& n): notification(n){};
    void calculateTotal();
     void confirmOrder() {
        notification.send();
    }
};

class OrderRepository {
public:
    void saveToDatabase(const Order& order);
};

class Payment {
public:
    void processPayment(const Order& order);
};

class InvoiceService {
public:
    void printInvoice(const Order& order);
};

int main(){
    SMSNotify sms;
    Order order(sms);
    order.confirmOrder();
}
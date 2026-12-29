#include <iostream>
using namespace std;

class Payment{
public:
    virtual void pay() = 0;
    virtual ~Payment() = default;
};

class RazorPay : public Payment{
public:
    void pay() override{
        cout<<"Payment done using RazorPay" <<endl;
    }
};

class PayPal : public Payment{
public:
    void pay() override{
    cout<<"Payment done using PayPal"<< endl;
     }
};

class Order{
    private:
    Payment& payment;

    public:
    Order(Payment& p): payment(p){}

    void checkout(){
        payment.pay();
    }
    
};

int main(){
    RazorPay razorpay;
    PayPal paypal;

    Order order1(razorpay);
    Order order2(paypal);

    order1.checkout();
    order2.checkout();

    return 0;
}
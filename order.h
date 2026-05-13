#ifndef ORDER
#define ORDER

enum class OrderType{
 Buy,
 Sell,
 Default
};

class Order{
private:
 OrderType oType;
 long quantity;
 long price;

public:

 //All the defaults are just to be explicit, there are no dynamic attributes
 //so custom definitions are unnecessary.

 Order();

 Order(OrderType, long, long);

 ~Order() = default;

 Order(const Order&) = default;
 Order& operator=(const Order&) = default;

 Order(Order&&) = default;
 Order& operator=(Order&&) = default;



 void printOrder() const;
 long getPrice() const;
 long getQuant() const;
 OrderType getOType() const;

 // friend function allows for access to priv attributes
 friend void match(Order&, Order&);


};

#endif

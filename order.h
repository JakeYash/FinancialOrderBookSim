#ifndef ORDER
#define ORDER

enum OrderType{
 Buy,
 Sell
};

class Order{
private:
 OrderType oType;
 long quantity;
 long price;

public:
 Order() = default;
 Order(OrderType, long, long);
 Order(const Order&);
 void printOrder() const;
 long getPrice() const;
 OrderType getOType() const;
 Order& operator=(const Order& o);
 friend int buyFirstMatch(Order&, Order&);
 friend int sellFirstMatch(Order&, Order&);


};

#endif

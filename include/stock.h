#ifndef STOCK
#define STOCK
#include "order.h"
#include "queue.h"
#include <map>


class Stock{
private:
 std::string ticker;
 std::map<long, Queue> buyMap;
 std::map<long, Queue> sellMap;
 long price;

public:
 Stock(std::string);
 
 ~Stock() = default;
 
 Stock(const Stock&) = default;
 Stock& operator=(const Stock&) = default;
 
 Stock(Stock&&) = default;
 Stock& operator=(Stock&&) = default;


 long getPrice() const;
 std::string getTicker() const;

 void BuyOrder(Order&);
 void SellOrder(Order&);

 void insertBuy(const Order&);
 void insertSell(const Order&);

 void printStock() const;
 int operator<(const Stock&) const;
};


#endif
